# 代码借鉴声明

本项目部分代码开发过程中参考了以下外部资源，特此声明以尊重原作者知识产权：

## 参考资源
- 来源：语雀文档（超维空间科技—欣然 发布）
- 链接：https://cwkj-tech.yuque.com/bsge84/ndzg5v/dcxgky0pgpq5l06s#
- 参考内容：无人机组装调试教程、环境配置及基础操作说明

## 项目信息
- 系统环境：Ubuntu 20.04、ROS-noetic、PX4 1.14
- vision_pose定位：
  - 启动文件：`src/robot_bringup/launch/cartographer_location.launch`（需配置端口和话题数据输入）
  - 数据处理：通过`src/location_to_mavros/src/location_to_mavros.cpp`融合雷达与高度传感器数据并发布

