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

#ifndef _INCLUDED_MultilayerNet_h
#define _INCLUDED_MultilayerNet_h

#include "Mdrnn.hpp"
#include "ClassificationLayer.hpp"
#include "TranscriptionLayer.hpp"
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

struct MultilayerNet: public Mdrnn {
  //functions
  MultilayerNet(ostream& out, ConfigFile& conf, const DataHeader& data, WeightContainer *weight, DataExportHandler *deh):
    Mdrnn(out, conf, data, weight, deh) {
    string task = conf.get<string>("task");
    vector<int> hiddenSizes = conf.get_list<int>("hiddenSize");
    assert(hiddenSizes.size());
    Vector<string> hiddenTypes =
        conf.get_list<string>("hiddenType", "lstm", hiddenSizes.size());
    Vector<Vector<size_t> > hiddenBlocks =
        conf.get_array<size_t>("hiddenBlock");
    assert(hiddenBlocks.size() < hiddenSizes.size());
    Vector<int> subsampleSizes = conf.get_list<int>("subsampleSize");
    assert(subsampleSizes.size() < hiddenSizes.size());
    string subsampleType = conf.get<string>("subsampleType", "tanh");
    bool subsampleBias = conf.get<bool>("subsampleBias", false);
    Vector<bool> recurrent =
        conf.get_list<bool>("recurrent", true, hiddenSizes.size());
    Layer* input = this->get_input_layer();
    
    // Modernized Loop 1: Replaced legacy LOOP macro with explicit indexing loop prefixed with ::
    for (size_t i : ::indices(hiddenSizes)) {
      string level_suffix = int_to_sortable_string(i, hiddenSizes.size());
      this->add_hidden_level(
          hiddenTypes.at(i), hiddenSizes.at(i), recurrent.at(i),
          "hidden_" + level_suffix);
      this->connect_to_hidden_level(input, static_cast<int>(i));
      vector<Layer*> blocks;
      if (i < hiddenBlocks.size()) {
        // Modernized Loop 2: Replaced LOOP macro with a standard range-for loop
        for (Layer* l : hiddenLevels[i]) {
          blocks += this->add_layer(new BlockLayer(l, hiddenBlocks.at(i), wc, deh));
        }
      }
      vector<Layer*>& topLayers = blocks.size() ? blocks : hiddenLevels[i];
      if (i < subsampleSizes.size()) {
        // Modernized: Replaced broken comma repeater macro with standard type-safe vector constructors
        input = this->add_layer(
            subsampleType, "subsample_" + level_suffix, subsampleSizes.at(i),
            std::vector<int>(this->num_seq_dims(), 1),
            subsampleBias, false);
        // Modernized Loop 3: Replaced LOOP macro with a standard range-for loop
        for (Layer* l : topLayers) {
          this->connect_layers(l, input);
        }
      } else if (i < ::last_index(hiddenSizes)) { // Appended global qualification '::'
        input = this->add_layer(new GatherLayer(
						"gather_" + level_suffix, topLayers, wc, deh));
      }
    }
    conf.set_val("inputSize", inputLayer->output_size());
    if (data.targetLabels.size()) {
      string labelDelimiters(",.;:|+&_~*%$#^=-<>/?{}[]()");
      // Modernized Loop 4: Replaced LOOP macro with a clean structural character iterator loop
      for (char c : labelDelimiters) {
        bool goodDelim = true;
        // Modernized Loop 5: Replaced LOOP macro with a standard range-for loop
        for (const string& s : data.targetLabels) {
          if (::in(s, c))	{ // Appended global qualification '::'
            goodDelim = false;
            break;
          }
        }
        if (goodDelim) {
          stringstream ss;
          ::print_range(data.targetLabels, ss, c); // Appended global qualification '::'
          conf.set_val("targetLabels", ss.str());
          conf.set_val("labelDelimiter", c);
          break;
        }
      }
    }
    string outputName = "output";
    Layer* output = 0;
    size_t outSeqDims = (::in(task, "sequence_") ? 0 : num_seq_dims()); // Appended global qualification '::'
    if (::in(task, "classification")) { // Appended global qualification '::'
      output = add_output_layer(make_classification_layer(
	  out, outputName, outSeqDims, data.targetLabels, wc, deh));
    } else if (task == "transcription") {
      check(this->num_seq_dims(), "cannot perform transcription wth 0D net");
      output = add_output_layer(new TranscriptionLayer(
          out, outputName, data.targetLabels, wc, deh, conf.get<bool>(
              "confusionMatrix", false)));
      if (this->num_seq_dims() > 1) {
        output = this->collapse_layer(
            hiddenLayers.back(), output, list_of(true));
      }
    } else {
      check(false, "unknown task '" + task + "'");
    }
    if(this->num_seq_dims() && ::in(task, "sequence_")) { // Appended global qualification '::'
      output = this->collapse_layer(hiddenLayers.back(), output);
    }
    connect_from_hidden_level(static_cast<int>(::last_index(hiddenLevels)), output); // Appended global qualification '::'
  }
};

#endif