#ifndef ILIDAR_HPP
#define ILIDAR_HPP

#include <algorithm>
#include <cmath>

#include "lidar_types/lidar_data.hpp"

class ILiDAR {
 public:
  ILiDAR(float max_distance = 1000.0, int32_t min_degree = 0,
         int32_t max_degree = 360, int32_t rotation = 0)
      : max_distance(max_distance),
        min_degree(min_degree),
        max_degree(max_degree),
        rotation(rotation) {
    this->min_degree = std::max(0, std::min(this->min_degree, 360));
    this->max_degree = std::max(0, std::min(this->max_degree, 360));
  }
  virtual bool get(LiDARDataWrapper &data) = 0;
  virtual ~ILiDAR() = default;

 protected:
  bool isDegreeInRange(float degree) const {
    if (min_degree <= max_degree) {
      return min_degree <= degree && degree < max_degree;
    }
    return (min_degree <= degree) || (degree < max_degree);
  }

  void insertPoint(LiDARDataWrapper &data, float degree, float dist_mm) const {
    if (isDegreeInRange(degree)) {
      float dist = std::min(max_distance, dist_mm);
      float rotated_degree = std::fmod(degree + rotation, 360.0f);
      if (rotated_degree < 0.0f) {
        rotated_degree += 360.0f;
      }
      data.insert(rotated_degree, dist);
    }
  }

  float max_distance;
  int32_t min_degree;
  int32_t max_degree;
  int32_t rotation;
};

#endif  // ILIDAR_HPP
