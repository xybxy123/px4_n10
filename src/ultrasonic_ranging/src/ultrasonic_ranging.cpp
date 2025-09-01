#include "ros/ros.h"
#include <iostream>
#include <string.h>
#include <string> 
#include <math.h>
#include <stdlib.h>       
#include <unistd.h>      
#include <serial/serial.h>
#include <std_msgs/Float32.h>

serial::Serial Robot_Serial; // 声明串口对象
ros::Publisher SonarPub;
ros::Timer timer1;
int EnLog = 0;

// 定时器回调：发送0xA0命令（根据手册，这是测距指令）
void SendTimerOut_Callback(const ros::TimerEvent&){
    unsigned char SendBuff[1];
    SendBuff[0] = 0xA0; // 发送0xA0命令（原代码是0x55，与手册不符）
    Robot_Serial.write(SendBuff, 1);
    if (EnLog) {
        ROS_INFO("发送测距命令: 0xA0");
    }
}

int main(int argc, char** argv)
{    
    std::string usart_port;
    int baud_data = 9600; // 手册指定波特率9600
    int Freq_t = 0;
    std::string topic_name;
    unsigned char RecBuff[5] = {0}; // 缓冲区至少3字节（手册说明返回3字节）
    std_msgs::Float32 sonarMsg;
    
    ros::init(argc, argv, "us100_to_ros");
    ros::NodeHandle nh_private("~");
    
    // 读取参数（默认值适配手册）
    nh_private.param<std::string>("port", usart_port, "/dev/ttyUSB0"); // 默认为ttyUSB0（常见串口）
    nh_private.param<std::string>("SonarPubName", topic_name, "ultrasonic"); // 与launch文件一致
    nh_private.param<int>("baud", baud_data, 9600);
    nh_private.param<int>("freq", Freq_t, 10); // 手册未限制，但建议不超过40Hz
    nh_private.param<int>("log", EnLog, 0); // 日志开关
    
    ros::NodeHandle node;
    // 创建定时器：按指定频率发送命令（避免频率过高导致数据拥堵）
    timer1 = node.createTimer(ros::Duration(1.0 / Freq_t), SendTimerOut_Callback); 
    SonarPub = node.advertise<std_msgs::Float32>(topic_name, 10);
    
    // 打印参数配置（便于调试）
    ROS_INFO("串口端口: %s", usart_port.c_str());
    ROS_INFO("发布话题: %s", topic_name.c_str());
    ROS_INFO("波特率: %d", baud_data);
    ROS_INFO("发送频率: %d Hz", Freq_t);
    
    // 打开串口
    try{
        Robot_Serial.setPort(usart_port);
        Robot_Serial.setBaudrate(baud_data);
        serial::Timeout to = serial::Timeout::simpleTimeout(500); // 超时时间延长到500ms（确保收到3字节）
        Robot_Serial.setTimeout(to);
        Robot_Serial.open();
    }
    catch (serial::IOException& e){
        ROS_ERROR_STREAM("[US100] 无法打开串口，请检查设备或权限: " << e.what());
        return -1; // 串口打开失败则退出
    }
    
    if (Robot_Serial.isOpen()){
        ROS_INFO_STREAM("[US100] 串口打开成功，开始通信...");
        Robot_Serial.flushInput(); // 清空缓冲区，避免残留数据干扰
    } else {
        ROS_ERROR_STREAM("[US100] 串口打开失败！");
        return -1;
    }
    
    // 主循环：读取并处理3字节返回数据
    while(ros::ok()){
        // 读取3字节数据（手册说明返回BYTE_H, BYTE_M, BYTE_L）
        size_t RecLength = Robot_Serial.read(RecBuff, 3);
        
        // 处理读到的数据
        if (RecLength == 3) { // 必须收到3字节才有效（手册明确说明）
            // 距离计算：(BYTE_H<<16 + BYTE_M<<8 + BYTE_L) / 1000（单位mm）
            uint32_t distance_raw = (RecBuff[0] << 16) | (RecBuff[1] << 8) | RecBuff[2];
            sonarMsg.data = distance_raw / 1000.0f; // 转换为mm（按手册公式）
            
            // 日志输出
            if (EnLog) {
                ROS_INFO("原始数据: 0x%02X 0x%02X 0x%02X → 距离: %.1f mm",
                         RecBuff[0], RecBuff[1], RecBuff[2], sonarMsg.data);
            }
            
            // 发布话题
            SonarPub.publish(sonarMsg);
            
        } else if (RecLength > 0) {
            // 数据不完整时打印提示（便于调试）
            ROS_WARN("收到不完整数据，长度: %zu 字节，数据: 0x%02X 0x%02X 0x%02X",
                     RecLength, RecBuff[0], RecBuff[1], RecBuff[2]);
        }
        
        ros::spinOnce();
    }
    
    // 关闭串口
    if (Robot_Serial.isOpen()) {
        Robot_Serial.close();
        ROS_INFO("[US100] 串口已关闭");
    }
    
    return 0;
}
