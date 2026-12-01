#include <gtest/gtest.h>

#include "config.hpp"

// LiDAR Config
// Parameter

TEST(LiDARConfigTest, DefaultValues) {
  auto root = get_config_file("../test/resources/lidar_config_default.toml");
  auto config = LiDARConfig(root);
  EXPECT_DOUBLE_EQ(config.robot_width, 800);
  EXPECT_DOUBLE_EQ(config.robot_length, 800);
  EXPECT_DOUBLE_EQ(config.repulsive_gain, 0.7);
  EXPECT_DOUBLE_EQ(config.influence_range, 200);
}

TEST(LiDARConfigTest, LoadRobotWidthFromToml) {
  auto root =
      get_config_file("../test/resources/lidar_config_robot_width.toml");
  auto config = LiDARConfig(root);
  EXPECT_DOUBLE_EQ(config.robot_width, 1200);
  EXPECT_DOUBLE_EQ(config.robot_length, 800);
  EXPECT_DOUBLE_EQ(config.repulsive_gain, 0.7);
  EXPECT_DOUBLE_EQ(config.influence_range, 200);
}

TEST(LiDARConfigTest, LoadRobotLengthFromToml) {
  auto root =
      get_config_file("../test/resources/lidar_config_robot_length.toml");
  auto config = LiDARConfig(root);
  EXPECT_DOUBLE_EQ(config.robot_width, 800);
  EXPECT_DOUBLE_EQ(config.robot_length, 1200);
  EXPECT_DOUBLE_EQ(config.repulsive_gain, 0.7);
  EXPECT_DOUBLE_EQ(config.influence_range, 200);
}

TEST(LiDARConfigTest, LoadRepulsiveGainFromToml) {
  auto root =
      get_config_file("../test/resources/lidar_config_repulsive_gain.toml");
  auto config = LiDARConfig(root);
  EXPECT_DOUBLE_EQ(config.robot_width, 800);
  EXPECT_DOUBLE_EQ(config.robot_length, 800);
  EXPECT_DOUBLE_EQ(config.repulsive_gain, 1.2);
  EXPECT_DOUBLE_EQ(config.influence_range, 200);
}

TEST(LiDARConfigTest, LoadInfluenceRangeFromToml) {
  auto root =
      get_config_file("../test/resources/lidar_config_influence_range.toml");
  auto config = LiDARConfig(root);
  EXPECT_DOUBLE_EQ(config.robot_width, 800);
  EXPECT_DOUBLE_EQ(config.robot_length, 800);
  EXPECT_DOUBLE_EQ(config.repulsive_gain, 0.7);
  EXPECT_DOUBLE_EQ(config.influence_range, 1200);
}

// LiDAR Device Config
TEST(LiDARDeviceConfigTest, RPLidarWithDevice) {
  auto root = get_config_file(
      "../test/resources/lidar_device_config_rplidar_with_device.toml");
  auto lidar_config = LiDARConfig(root);

  ASSERT_EQ(lidar_config.devices.size(), 1);
  auto device_config = lidar_config.devices.at("rplidar");
  EXPECT_EQ(device_config.backend, "rplidar");
  ASSERT_TRUE(device_config.device.has_value());
  EXPECT_EQ(device_config.device.value(), "/dev/ttyUSB0");
  EXPECT_EQ(device_config.max_distance, 1000);
  EXPECT_EQ(device_config.min_degree, 0);
  EXPECT_EQ(device_config.max_degree, 360);
}

TEST(LiDARDeviceConfigTest, RPLidarWithNoDevice) {
  EXPECT_THROW(
      LiDARConfig(get_config_file(
          "../test/resources/lidar_device_config_rplidar_with_no_device.toml")),
      std::runtime_error);
}

TEST(LiDARDeviceConfigTest, YDLidarWithDevice) {
  auto root = get_config_file(
      "../test/resources/lidar_device_config_ydlidar_with_device.toml");
  auto lidar_config = LiDARConfig(root);

  ASSERT_EQ(lidar_config.devices.size(), 1);
  auto device_config = lidar_config.devices.at("ydlidar");
  EXPECT_EQ(device_config.backend, "ydlidar");
  ASSERT_TRUE(device_config.device.has_value());
  EXPECT_EQ(device_config.device.value(), "/dev/ttyUSB0");
  EXPECT_EQ(device_config.max_distance, 1000);
  EXPECT_EQ(device_config.min_degree, 0);
  EXPECT_EQ(device_config.max_degree, 360);
}

TEST(LiDARDeviceConfigTest, YDLidarWithNoDevice) {
  EXPECT_THROW(
      LiDARConfig(get_config_file(
          "../test/resources/lidar_device_config_ydlidar_with_no_device.toml")),
      std::runtime_error);
}

TEST(LiDARDeviceConfigTest, RandomBackend) {
  auto root =
      get_config_file("../test/resources/lidar_device_config_random.toml");
  auto lidar_config = LiDARConfig(root);

  ASSERT_EQ(lidar_config.devices.size(), 1);
  auto device_config = lidar_config.devices.at("random");
  EXPECT_EQ(device_config.backend, "random");
  EXPECT_FALSE(device_config.device.has_value());
  EXPECT_EQ(device_config.max_distance, 1000);
  EXPECT_EQ(device_config.min_degree, 0);
  EXPECT_EQ(device_config.max_degree, 360);
}
