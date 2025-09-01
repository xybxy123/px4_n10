#include <ros/ros.h>
#include <geometry_msgs/PoseStamped.h>
#include <mavros_msgs/CommandBool.h>
#include <mavros_msgs/SetMode.h>
#include <mavros_msgs/State.h>
#include <cmath>

using namespace std;

mavros_msgs::State current_state;
geometry_msgs::PoseStamped curr_pos;   // Current position of the drone

// Callback for FCU state
void state_cb(const mavros_msgs::State::ConstPtr& msg){
    current_state = *msg;
}

// Callback for current position
void arrive_pos(const geometry_msgs::PoseStamped::ConstPtr& msg){
    curr_pos = *msg;
}

// Check if target position is reached (tolerance ±0.2m)
bool checkArrived(const geometry_msgs::PoseStamped& target) {
    return (fabs(curr_pos.pose.position.x - target.pose.position.x) <= 0.2 &&
            fabs(curr_pos.pose.position.y - target.pose.position.y) <= 0.2 &&
            fabs(curr_pos.pose.position.z - target.pose.position.z) <= 0.2);
}

int main(int argc, char **argv)
{
    ros::init(argc, argv, "offb_node");
    ros::NodeHandle nh;

    // ROS subscribers and publishers
    ros::Subscriber state_sub = nh.subscribe<mavros_msgs::State>(
        "mavros/state", 10, state_cb);
    ros::Publisher local_pos_pub = nh.advertise<geometry_msgs::PoseStamped>(
        "mavros/setpoint_position/local", 10);
    ros::ServiceClient arming_client = nh.serviceClient<mavros_msgs::CommandBool>(
        "mavros/cmd/arming");
    ros::ServiceClient set_mode_client = nh.serviceClient<mavros_msgs::SetMode>(
        "mavros/set_mode");
    ros::Subscriber local_pos_sub = nh.subscribe<geometry_msgs::PoseStamped>(
        "mavros/local_position/pose", 10, arrive_pos);

    ros::Rate rate(20.0);  // Publish rate > 2Hz

    // Wait for FCU connection
    while(ros::ok() && !current_state.connected){
        ros::spinOnce();
        rate.sleep();
    }
    ROS_INFO("FCU connected");

    // Initial target position
    geometry_msgs::PoseStamped pose;  
    pose.pose.position.x = 0;
    pose.pose.position.y = 0;
    pose.pose.position.z = 0.5;

    // Send initial setpoints before switching to OFFBOARD mode
    for(int i = 100; ros::ok() && i > 0; --i){
        local_pos_pub.publish(pose);
        ros::spinOnce();
        rate.sleep();
    }

    // Service messages for mode and arming
    mavros_msgs::SetMode offb_set_mode;
    offb_set_mode.request.custom_mode = "OFFBOARD";
    mavros_msgs::CommandBool arm_cmd;
    arm_cmd.request.value = true;
    mavros_msgs::CommandBool disarm_cmd;
    disarm_cmd.request.value = false;

    ros::Time last_request = ros::Time::now();

    // State machine definition
    enum State {
        TAKEOFF, 
        HOVER_1, 
        MOVE_FORWARD,  // Fixed spelling: "FOWARD" → "FORWARD"
        HOVER_2, 
        MOVE_LEFT, 
        HOVER_3,
        MOVE_BACK, 
        HOVER_4,  // Fixed spelling: "HEVER" → "HOVER"
        MOVE_RIGHT,
        HOVER_5,  // Fixed spelling: "HEVER" → "HOVER"
        MOVE_DOWN,
        LANDING, 
        AUTOLAND, 
        DONE
    };
    State current_state_machine = TAKEOFF;
    ros::Time state_start_time = ros::Time::now();

    while(ros::ok()){
        // Mode switching and arming logic
        if(current_state.mode != "OFFBOARD" &&
           (ros::Time::now() - last_request > ros::Duration(5.0))){
            if(set_mode_client.call(offb_set_mode) && offb_set_mode.response.mode_sent){
                ROS_INFO("Offboard enabled");
            }
            last_request = ros::Time::now();
        } else {
            if(!current_state.armed &&
               (ros::Time::now() - last_request > ros::Duration(5.0))){
                if(arming_client.call(arm_cmd) && arm_cmd.response.success){
                    ROS_INFO("Vehicle armed");
                }
                last_request = ros::Time::now();
            }
        }

        // State machine logic
        switch(current_state_machine) {
            case TAKEOFF:
                pose.pose.position.x = 0;
                pose.pose.position.y = 0;
                pose.pose.position.z = 0.5;
                
                if(checkArrived(pose)) {
                    ROS_INFO("Reached takeoff altitude, starting hover");
                    current_state_machine = HOVER_1;
                    state_start_time = ros::Time::now();
                }
                break;
                
            case HOVER_1:
                // Hover for 10s, then move forward
                if(ros::Time::now() - state_start_time > ros::Duration(10.0)) {
                    ROS_INFO("Hover complete, moving forward");
                    current_state_machine = MOVE_FORWARD;
                    // Set target: move 1m forward (x+1, assuming x is forward)
                    pose = curr_pos;
                    pose.pose.position.x += 1.0; 
                }
                break;
                
            case MOVE_FORWARD:
                if(checkArrived(pose)) {
                    ROS_INFO("Reached forward position, starting hover");
                    current_state_machine = HOVER_2;
                    state_start_time = ros::Time::now();
                }
                break;
                
            case HOVER_2:
                // Hover for 5s, then move left
                if(ros::Time::now() - state_start_time > ros::Duration(5.0)) {
                    ROS_INFO("Hover complete, moving left");
                    current_state_machine = MOVE_LEFT;
                    // Set target: move 1m left (y+1, assuming y is left)
                    pose = curr_pos;
                    pose.pose.position.y += 1.0; 
                }
                break;
            
            case MOVE_LEFT:
                if(checkArrived(pose)) {
                    ROS_INFO("Reached left position, starting hover");
                    current_state_machine = HOVER_3;
                    state_start_time = ros::Time::now();
                }
                break;

            case HOVER_3:
                // Hover for 5s, then move back
                if(ros::Time::now() - state_start_time > ros::Duration(5.0)) {
                    ROS_INFO("Hover complete, moving back");
                    current_state_machine = MOVE_BACK;
                    // Set target: move 1m back (x-1)
                    pose = curr_pos;
                    pose.pose.position.x -= 1.0; 
                }
                break;

            case MOVE_BACK:
                if(checkArrived(pose)) {
                    ROS_INFO("Reached back position, starting hover");
                    current_state_machine = HOVER_4;
                    state_start_time = ros::Time::now();
                }
                break;

            case HOVER_4:
                // Hover for 5s, then move right
                if(ros::Time::now() - state_start_time > ros::Duration(5.0)) {
                    ROS_INFO("Hover complete, moving right");
                    current_state_machine = MOVE_RIGHT;
                    // Set target: move 1m right (y-1)
                    pose = curr_pos;
                    pose.pose.position.y -= 1.0; 
                }
                break;

            case MOVE_RIGHT:
                if(checkArrived(pose)) {
                    ROS_INFO("Reached right position, starting hover");
                    current_state_machine = HOVER_5;
                    state_start_time = ros::Time::now();
                }
                break;

            case HOVER_5:
                // Hover for 5s, then move down
                if(ros::Time::now() - state_start_time > ros::Duration(5.0)) {
                    ROS_INFO("Hover complete, moving down");
                    current_state_machine = MOVE_DOWN;
                    // Set target: lower to 0.08m
                    pose = curr_pos;
                    pose.pose.position.z = 0.08;
                }
                break;

            case MOVE_DOWN:  // Fixed: semicolon → colon
                if(checkArrived(pose)) {
                    ROS_INFO("Reached down position, starting landing");
                    current_state_machine = AUTOLAND;
                    state_start_time = ros::Time::now();
                }
                break;

            case AUTOLAND: {
                mavros_msgs::SetMode land_set_mode;
                land_set_mode.request.custom_mode = "AUTO.LAND";  
                bool mode_sent = set_mode_client.call(land_set_mode) && land_set_mode.response.mode_sent;

                // Check if landed and disarmed (with timeout)
                if ((mode_sent && current_state.mode == "AUTO.LAND" && !current_state.armed) ||
                    (ros::Time::now() - state_start_time > ros::Duration(30.0))) {  // 30s timeout
                    if (current_state.armed) {
                        arming_client.call(disarm_cmd);  // Force disarm if needed
                    }
                    ROS_INFO("Drone has landed");
                    ros::shutdown();
                }
                break;
            }

            default:
                ROS_ERROR("Unknown state");
                current_state_machine = DONE;
                break;
        }

        local_pos_pub.publish(pose);
        ros::spinOnce();
        rate.sleep();
    }

    return 0;
}
