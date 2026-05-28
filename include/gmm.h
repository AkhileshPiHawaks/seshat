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
    along with SESHAT.  If not, see <http://www.gnu.org/licenses/>.
*/
#ifndef __GMM__
#define __GMM__

#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cfloat>
#include <memory>
#include <vector>
#include <optional>
#include <fstream>

/**
 * @class GMM
 * @brief Gaussian Mixture Model for probability density estimation
 */
class GMM {
  int C, D, G;  // Classes, Dimensions, Gaussians
  std::vector<std::vector<float>> invcov;  // Inverse covariance matrices
  std::vector<std::vector<float>> mean;     // Mean vectors
  std::vector<std::vector<float>> weight;   // Mixture weights
  std::vector<float> prior;                 // Prior probabilities
  std::vector<float> det;                   // Determinants

  void loadModel(const std::string& filepath);
  [[nodiscard]] float pdf(int c, const float* v) const;

 public:
  explicit GMM(const std::string& model_path);
  ~GMM() = default;
  
  // Delete copy/move to prevent accidental duplication
  GMM(const GMM&) = delete;
  GMM& operator=(const GMM&) = delete;
  GMM(GMM&&) = default;
  GMM& operator=(GMM&&) = default;

  /**
   * @brief Compute posterior probabilities for a feature vector
   * @param x Input feature vector
   * @param pr Output posterior probabilities (must have size C)
   */
  void posterior(const float* x, float* pr) const;
};

#endif
