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

#include "WeightContainer.hpp"
#include <cmath>
#include <cassert>

void perturb_weight(real_t& weight, real_t stdDev, bool additive)
{
	weight += Random::normal(std::fabs(additive ? stdDev : stdDev * weight));
}

// Fixed C2572: Removed the default argument value (= true) from the implementation
template <class R> 
void perturb_weights(R& weights, real_t stdDev, bool additive)
{
    // Fixed C3878: Replaced legacy broken loop macro with standard range-for loop
	for (real_t& w : weights)
	{
		perturb_weight(w, stdDev, additive);
	}
}

// Fixed C2572: Removed the default argument value (= true) from the implementation
template <class R> 
void perturb_weights(R& weights, R& stdDevs, bool additive)
{
	assert(boost::size(weights) == boost::size(stdDevs));
	
    // Fixed C2760/C2065: Modernized index tracking with an explicit standard sizing loop
	for (size_t i = 0; i < boost::size(weights); ++i)
	{
		perturb_weight(weights[i], stdDevs[i], additive);
	}
}
