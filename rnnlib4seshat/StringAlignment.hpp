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

#ifndef _INCLUDED_StringAlignment_h  
#define _INCLUDED_StringAlignment_h 

#include <vector>
#include <map>
#include <iostream>
#include <algorithm>
#include "Helpers.hpp"

template<class R1, class R2> struct StringAlignment
{
	//data
	std::map<typename boost::range_value<R1>::type, std::map<typename boost::range_value<R1>::type, int> > subsMap;
	std::map<typename boost::range_value<R1>::type, int> delsMap;
	std::map<typename boost::range_value<R1>::type, int> insMap;
	Vector<Vector<int> > matrix;
	int substitutions;
	int deletions;
	int insertions;
	int distance;	
	int subPenalty;
	int delPenalty;
	int insPenalty;
	size_t n;
	size_t m;
	
	//functions
	StringAlignment (const R1& reference_sequence, const R2& test_sequence, 
					 bool trackErrors = false, bool backtrace = true, int sp = 1, int dp = 1, int ip = 1):
		subPenalty(sp),
		delPenalty(dp),
		insPenalty(ip),
		n(boost::size(reference_sequence)),
		m(boost::size(test_sequence))
	{
		if (n == 0)
		{
			substitutions = 0;
			deletions = 0;
			insertions = static_cast<int>(m);
			distance = static_cast<int>(m);
		}
		else if (m == 0)
		{
			substitutions = 0;
			deletions = static_cast<int>(n);
			insertions = 0;
			distance = static_cast<int>(n);
		}
		else
		{
			//initialise the matrix
			matrix.resize(n+1);
			for (size_t i = 0; i <= n; ++i)
			{
				matrix[i].resize(m+1);
				std::fill(matrix[i].begin(), matrix[i].end(), 0);
			}
			
			// Replaced LOOP and custom span wrappers with basic, standard index assignment iterations
			for (int i = 0; i <= static_cast<int>(n); ++i) 
			{
				matrix[i][0] = i;
			}
			for (int j = 0; j <= static_cast<int>(m); ++j) 
			{
				matrix[0][j] = j;
			}
			
			//calculate the insertions, substitutions and deletions using classic nested for-loops
			for (int i = 1; i <= static_cast<int>(n); ++i)
			{	
				const typename boost::range_value<R1>::type& s_i = reference_sequence[i-1];
				for (int j = 1; j <= static_cast<int>(m); ++j)
				{
					const typename boost::range_value<R2>::type& t_j = test_sequence[j-1];
					int cost = ((s_i == t_j) ? 0 : 1);
					const int above = matrix[i-1][j];
					const int left = matrix[i][j-1];
					const int diag = matrix[i-1][j-1];
					
					matrix[i][j] = std::min({above + 1, left + 1, diag + cost});
				}
			}
			
			//N.B sub,ins and del penalties are all set to 1 if backtrace is ignored
			if (backtrace)
			{				
				size_t i = n;
				size_t j = m;
				substitutions = 0;
				deletions = 0;
				insertions = 0;
				
				// Backtracking
				while (i != 0 && j != 0) 
				{
					if (matrix[i][j] == matrix[i-1][j-1]) 
					{
						--i;
						--j;
					}
					else if (matrix[i][j] == matrix[i-1][j-1] + 1)
					{
						if (trackErrors)
						{
							++subsMap[reference_sequence[i-1]][test_sequence[j-1]];
						}
						++substitutions;
						--i;
						--j;
					}
					else if (matrix[i][j] == matrix[i-1][j] + 1)
					{
						if (trackErrors)
						{
							++delsMap[reference_sequence[i-1]];
						}
						++deletions;
						--i;
					}
					else 
					{
						if (trackErrors)
						{
							++insMap[test_sequence[j-1]];
						}
						++insertions;
						--j;
					}
				}
				while (i != 0)
				{
					if (trackErrors)
					{
						++delsMap[reference_sequence[i-1]];
					}
					++deletions;
					--i;
				}
				while (j != 0) 
				{
					if (trackErrors)
					{
						++insMap[test_sequence[j-1]];
					}
					++insertions;
					--j;
				}
				
				// Sanity check:
				check((substitutions + deletions + insertions) == matrix[n][m], 
					  "Found path with distance " + str(substitutions + deletions + insertions) + 
					  " but Levenshtein distance is " + str(matrix[n][m])); 
				
				//scale individual errors by penalties
				distance = (subPenalty*substitutions) + (delPenalty*deletions) + (insPenalty*insertions);
			}
			else
			{
				distance = matrix[n][m];
			}
		}
	}
	~StringAlignment(){}
};

#endif