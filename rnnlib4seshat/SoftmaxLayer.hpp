/*Copyright 2014 Francisco Alvaro

This file is part of SESHAT.

  SESHAT is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  SESHAT is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with SESHAT.  If not, see <http://gnu.org>.

This file is a modification of the RNNLIB original software covered by
the following copyright and permission notice:
*/
/*Copyright 2009,2010 Alex Graves

This file is part of RNNLIB.

RNNLIB is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

RNNLIB is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with RNNLIB.  If not, see <http://gnu.org>.*/

#ifndef _INCLUDED_SoftmaxLayer_h
#define _INCLUDED_SoftmaxLayer_h

#include <boost/algorithm/minmax_element.hpp>
#include <algorithm> 
#include <tuple>     
#include "NetworkOutput.hpp"
#include "Log.hpp"
#include "Layer.hpp"

struct SoftmaxLayer : public FlatLayer {
    // data
    std::vector<std::string> targetLabels;
    SeqBuffer<Log<real_t>> logActivations;
    SeqBuffer<Log<real_t>> unnormedlogActivations;
    SeqBuffer<real_t> unnormedActivations;

    // functions
    SoftmaxLayer(const std::string& name, size_t numSeqDims,
                 const std::vector<std::string>& labs,
                 WeightContainer* wc, DataExportHandler* deh)
        : FlatLayer(name, numSeqDims, labs.size(), wc, deh),
          targetLabels(labs),
          logActivations(this->output_size()),
          unnormedlogActivations(this->output_size()),
          unnormedActivations(this->output_size()) {
        display(this->outputActivations, "outputActivations");
    }

    void start_sequence() {
        Layer::start_sequence();
        logActivations.reshape(this->inputActivations);
        unnormedlogActivations.reshape(logActivations);
        unnormedActivations.reshape(logActivations);
    }

    void feed_forward(const std::vector<int>& coords) {
        // transform to log scale and centre inputs on 0 for safer exponentiation
        View<Log<real_t>> unnormedLogActs = unnormedlogActivations[coords];
        View<real_t> inputActs = this->inputActivations[coords];
        real_t offset = pair_mean(minmax(inputActs));

        size_t numElements = inputActs.size();
        for (size_t i = 0; i < numElements; ++i) {
            unnormedLogActs[i] = Log<real_t>(inputActs[i] - offset, true);
        }

        // apply exponential
        View<real_t> unnormedActs = unnormedActivations[coords];
        std::transform(unnormedLogActs.begin(), unnormedLogActs.end(),
                       unnormedActs.begin(),
                       [](Log<real_t> l) { return l.exp(); }); // Fixed: Changed 'const Log<real_t>&' to non-const 'Log<real_t>'

        // normalise
        real_t Z = sum(unnormedActs);
        range_divide_val(this->outputActivations[coords], unnormedActs, Z);
        range_divide_val(logActivations[coords], unnormedLogActs, Log<real_t>(Z));
    }

    void feed_back(const std::vector<int>& coords) {
        View<real_t> outActs = this->outputActivations[coords];
        View<real_t> outErrs = this->outputErrors[coords];
        View<real_t> inErrs = this->inputErrors[coords];
        real_t Z = inner_product(outActs, outErrs);

        // Replaced broken template zip calls with explicit, clean sequential initialization loops
        size_t numElements = inErrs.size();
        for (size_t i = 0; i < numElements; ++i) {
            inErrs[i] = outActs[i] * (outErrs[i] - Z);
        }
    }
};

#endif