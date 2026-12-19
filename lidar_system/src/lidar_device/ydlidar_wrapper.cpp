#include "ydlidar_wrapper.hpp"

#include <cmath>
#include <filesystem>
#include <stdexcept>
#include <string>

#include "CYdLidar.h"

YdlidarWrapper::YdlidarWrapper(std::string device, float max_distance,
                               int32_t min_degree, int32_t max_degree,
                               int32_t rotation)
    : ILiDAR(max_distance, min_degree, max_degree, rotation) {
  if (!std::filesystem::exists(device)) {
    throw std::runtime_error("Device file does not exist: " + device);
  }

  lidar = std::make_unique<CYdLidar>();

  lidar->setlidaropt(LidarPropSerialPort, device.c_str(), device.size());

  int baudrate = 230400;
  lidar->setlidaropt(LidarPropSerialBaudrate, &baudrate, sizeof(int));

  int lidar_type = TYPE_TOF;
  lidar->setlidaropt(LidarPropLidarType, &lidar_type, sizeof(int));

  int device_type = YDLIDAR_TYPE_SERIAL;
  lidar->setlidaropt(LidarPropDeviceType, &device_type, sizeof(int));

  int sample_rate = 20;
  lidar->setlidaropt(LidarPropSampleRate, &sample_rate, sizeof(int));

  int abnormal_check_count = 4;
  lidar->setlidaropt(LidarPropAbnormalCheckCount, &abnormal_check_count,
                     sizeof(int));

  bool fixed_resolution = false;
  lidar->setlidaropt(LidarPropFixedResolution, &fixed_resolution, sizeof(bool));

  bool reversion = false;
  lidar->setlidaropt(LidarPropReversion, &reversion, sizeof(bool));

  bool inverted = false;
  lidar->setlidaropt(LidarPropInverted, &inverted, sizeof(bool));

  bool auto_reconnect = true;
  lidar->setlidaropt(LidarPropAutoReconnect, &auto_reconnect, sizeof(bool));

  bool single_channel = false;
  lidar->setlidaropt(LidarPropSingleChannel, &single_channel, sizeof(bool));

  bool intensity = false;
  lidar->setlidaropt(LidarPropIntenstiy, &intensity, sizeof(bool));

  bool support_motor_dtr = false;
  lidar->setlidaropt(LidarPropSupportMotorDtrCtrl, &support_motor_dtr,
                     sizeof(bool));

  float max_angle = 180.0f;
  lidar->setlidaropt(LidarPropMaxAngle, &max_angle, sizeof(float));
  float min_angle = -180.0f;
  lidar->setlidaropt(LidarPropMinAngle, &min_angle, sizeof(float));

  float max_range = 64.0f;
  lidar->setlidaropt(LidarPropMaxRange, &max_range, sizeof(float));
  float min_range = 0.05f;
  lidar->setlidaropt(LidarPropMinRange, &min_range, sizeof(float));

  float frequency = 8.0f;
  lidar->setlidaropt(LidarPropScanFrequency, &frequency, sizeof(float));

  if (!lidar->initialize()) {
    std::string error = lidar->DescribeError();
    lidar.reset();
    throw std::runtime_error("Failed to initialize YDLIDAR: " + error);
  }

  if (!lidar->turnOn()) {
    std::string error = lidar->DescribeError();
    lidar->disconnecting();
    lidar.reset();
    throw std::runtime_error("Failed to turn on YDLIDAR: " + error);
  }
}

bool YdlidarWrapper::get(LiDARDataWrapper &data) {
  if (!lidar) {
    return false;
  }

  LaserScan scan;
  if (!lidar->doProcessSimple(scan)) {
    return false;
  }

  for (const auto &point : scan.points) {
    if (point.range <= 0.0f) {
      continue;
    }

    float degree = point.angle * 180.0f / static_cast<float>(M_PI);
    if (degree < 0.0f) {
      degree += 360.0f;
    }
    if (degree >= 360.0f) {
      degree = std::fmod(degree, 360.0f);
    }

    insertPoint(data, degree, point.range * 1000.0f);
  }

  return true;
}

YdlidarWrapper::~YdlidarWrapper() {
  if (lidar) {
    lidar->turnOff();
    lidar->disconnecting();
  }
  lidar.reset();
}
