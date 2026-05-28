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
#pragma once

#include <cstdio>
#include <cstdlib>
#include <climits>
#include <vector>
#include <memory>
#include <optional>

/**
 * @struct Punto
 * @brief Represents a 2D point with float coordinates
 */
struct Punto {
    float x, y;

    explicit Punto(float vx = 0.0f, float vy = 0.0f) noexcept
        : x(vx), y(vy) {}
};

/**
 * @class Stroke
 * @brief Represents a sequence of points forming a single stroke
 * 
 * Uses modern C++ containers for memory management.
 */
class Stroke {
    std::vector<Punto> points;  // Modern replacement for raw Punto* array
    int id;                      // InkML identifier

 public:
    // Coordinates of the region it defines
    int rx, ry, rs, rt;
    int cx, cy;  // Centroid

    // Constructors
    explicit Stroke(int num_points);
    Stroke(int num_points, FILE* fd);
    explicit Stroke(FILE* fd);
    Stroke(const std::string& str, int inkml_id);

    // Destructor (default is fine with std::vector)
    ~Stroke() = default;

    // Prevent unintended copying, allow moving
    Stroke(const Stroke&) = default;
    Stroke& operator=(const Stroke&) = default;
    Stroke(Stroke&&) = default;
    Stroke& operator=(Stroke&&) = default;

    // Modern accessors
    [[nodiscard]] constexpr Punto* data() noexcept {
        return points.data();
    }

    [[nodiscard]] constexpr const Punto* data() const noexcept {
        return points.data();
    }

    [[nodiscard]] constexpr int getNumPoints() const noexcept {
        return static_cast<int>(points.size());
    }

    [[nodiscard]] constexpr int getId() const noexcept {
        return id;
    }

    // Safe element access
    [[nodiscard]] std::optional<Punto> get(int idx) const noexcept {
        if (idx >= 0 && idx < static_cast<int>(points.size())) {
            return points[idx];
        }
        return std::nullopt;
    }

    // Legacy interface (deprecated, for compatibility)
    [[deprecated("Use get() for safe access")]]
    void set(int idx, const Punto* p);

    [[deprecated("Use get() for safe access")]]
    Punto* get_ptr(int idx) noexcept {
        if (idx >= 0 && idx < static_cast<int>(points.size())) {
            return &points[idx];
        }
        return nullptr;
    }

    [[deprecated("Use getNumPoints()")]]
    int getNpuntos() const noexcept {
        return getNumPoints();
    }

    [[deprecated("Use getId()")]]
    int getId_legacy() const noexcept {
        return getId();
    }

    void print() const;

    [[nodiscard]] float min_dist(const Stroke& st) const;

    // Modern iterators
    [[nodiscard]] auto begin() noexcept { return points.begin(); }
    [[nodiscard]] auto end() noexcept { return points.end(); }
    [[nodiscard]] auto begin() const noexcept { return points.begin(); }
    [[nodiscard]] auto end() const noexcept { return points.end(); }
};
