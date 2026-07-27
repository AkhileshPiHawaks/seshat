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

#ifndef _INCLUDED_DataSequence_h  
#define _INCLUDED_DataSequence_h  

#include <vector>
#include <iostream>
#include <iterator>
#include <string>
#include <sstream>
#include <boost/bimap.hpp>
#include "Helpers.hpp"
#include "SeqBuffer.hpp"

template<class R> static string label_seq_to_str(const R& labelSeq, const vector<string>& alphabet, const string& delim = " ")
{
	stringstream ss;
	if (boost::size(labelSeq) == 0) return "";
	
	typename range_const_iterator<R>::type it = boost::begin(labelSeq);
	typename range_const_iterator<R>::type e = boost::end(labelSeq);
	
	// Safely determine the final sequence baseline iterator using a standard distance configuration
	typename range_const_iterator<R>::type last_item = e;
	if (it != e) {
		--last_item;
	}

	for (; it != e; ++it)
	{
		if (in_range(alphabet, *it))
		{
			ss << alphabet[*it];
		}
		else
		{
			ss << "<NULL>";
		}
		if (it != last_item)
		{
			ss << delim;
		}
	}
	return ss.str();
}

static vector<int> str_to_label_seq(const string& labelSeqString, const vector<string>& alphabet)
{
	static vector<int> v;
	v.clear();
	stringstream ss(labelSeqString);
	string lab;
	while(ss >> lab)
	{
		// Explicitly qualified via global '::' and forced matching variable casting configurations
		size_t idx = ::index(alphabet, lab);
		if (idx != alphabet.size())
		{
			v += static_cast<int>(idx);
		}
	}
	return v;
}

struct DataSequence
{
	//data
	SeqBuffer<real_t> inputs;
	SeqBuffer<int> inputClasses;
	SeqBuffer<real_t> targetPatterns;
	SeqBuffer<int> targetClasses;
	SeqBuffer<real_t> importance;
	vector<int> targetLabelSeq;
	vector<string> targetWordSeq;
	string tag;
	
	//functions
	DataSequence(const DataSequence& ds):
		inputs(ds.inputs),
		inputClasses(ds.inputClasses),
		targetPatterns(ds.targetPatterns),
		targetClasses(ds.targetClasses),
		importance(ds.importance),
		targetLabelSeq(ds.targetLabelSeq),
		tag(ds.tag)
	{
	}
	DataSequence(size_t inputDepth = 0, size_t targetPattDepth = 0):
		inputs(inputDepth),
		inputClasses(0),
		targetPatterns(targetPattDepth),
		targetClasses(0),
		importance(0)
	{
	}
	size_t num_timesteps() const
	{
		return inputs.seq_size();
	}	
	void print(ostream& out, vector<string>* targetLabels = 0, vector<string>* inputLabels = 0) const
	{
		PRINT(tag, out);
		out << "input shape = (" << inputs.shape << ")" << endl;
		out << "timesteps = " << inputs.seq_size() << endl;
		if (targetLabelSeq.size() && targetLabels)
		{
			out << "target label sequence:" << endl;
			out << label_seq_to_str(this->targetLabelSeq, *targetLabels) << endl;
		}
		if (targetPatterns.size())
		{
			out << "target shape = (" << targetPatterns.shape << ")" << endl;
		}
		if (verbose)
		{
			if(targetClasses.size() && targetLabels)
			{
				out << label_seq_to_str(this->targetClasses.data, *targetLabels) << endl;
			}
			if(inputClasses.size() && inputLabels)
			{
				out << label_seq_to_str(this->inputClasses.data, *inputLabels) << endl;
			}
		}
	}
};
static ostream& operator <<(ostream& out, const DataSequence& seq)
{
	seq.print(out);
	return out;
}

#endif