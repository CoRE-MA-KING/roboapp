# LiDAR System

## 環境構築

1. 依存関係のインストール

   ```bash
   eval "$(mise activate)"
   mise i
   ```

2. 依存関係のインストール

   `mise deps`

## 実行方法

1. ビルド

   - `mise build`
   - `build/processor`、`build/sender`、`build/viewer` に実行ファイルが生成されます

2. 実行

   - `processor`
     - LiDARデータの取得、障害物回避の計算を行うソフトです
     - `mise start` もしくは `./build/processor` で実行します
   - `viewer`
     - 点群情報を可視化するソフトです
     - `./build/viewer` で実行します

## 設定ファイル

設定ファイルは `config.toml` です。

```toml
[lidar]
# ロボットの幅（左右） (mm)
robot_width = 800
# ロボットの長さ（前後） (mm)
robot_length = 800
# 斥力計算のゲイン
repulsive_gain = 0.7
# 斥力計算の範囲 (mm)
influence_range = 200
# データの有効期間 (秒)
duration_seconds = 1

[lidar.devices.foo]
# LiDARデバイスの種類（random / rplidar / ydlidar）
backend = "random"
# LiDARの接続先（rplidar / ydlidar のみ）
device = "/dev/ttyUSB0"
# 取り付け位置（左右）・ロボット座標系（右が正） (mm)
x = 0
# 取り付け位置（前後）・ロボット座標系（前が正） (mm)
y = 0
# 取り付け角度（度単位、反時計・左回りが正）
rotation = 0
# LiDARの最大距離（この距離に丸める） (mm)
max_distance = 1000
# LiDARの検出角度（下限）
min_degree = 0
# LiDARの検出角度（上限）
max_degree = 360
```

## 座標系

### 描画

- OpenCVの座標系（右手系）
  - 右方向がX軸正方向
  - 下方向がY軸正方向
  - 角度は0度が右方向で、時計回りに増加

### Random LiDAR

- OpenCVの座標系（右手系）
  - 角度は時計回りに増加

### RPLiDAR（A2M8）

- 本体から出ているケーブルの向きが180度です
  - 写真の向きの場合、右が0度、左が180度
  - ケーブルの反対側が0度
  - 角度は時計回りに増加

![左側にケーブルを出したRPLiDAR A2M8](./docs/image/rplidar.avif)

### YDLIDAR（TSA）

- ボーレート 230400 bps（ToF・双方向シリアル通信）で接続します
- 角度は時計回りに増加します（0〜360度）
