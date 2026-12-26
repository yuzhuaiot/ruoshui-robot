/**
 * 作者：钰珠AIOT
 * 时间：2025.7.24
 * 版本：v1.0
 * 功能：通过语音控制智能小车前进、后退、左转、右转
 */

#include "car_controller.h"
#include <driver/gpio.h>


// 初始化直流电机的引脚
void CarController::MotorInit()
{
    gpio_config_t config = {
        .pin_bit_mask = (1ULL << motor_lf_fwd) | (1ULL << motor_lf_bwd) | (1ULL << motor_rf_fwd) | (1ULL << motor_rf_bwd) ,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE};

    ESP_ERROR_CHECK(gpio_config(&config));

    gpio_set_level(motor_lf_fwd, 0);
    gpio_set_level(motor_lf_bwd, 0);
    gpio_set_level(motor_rf_fwd, 0);
    gpio_set_level(motor_rf_bwd, 0);
}


void CarController::log_eagle(){
    ESP_LOGI("Eagle_Car ---------------> ","LF_FWD=%d, LF_BWD=%d, RF_FWD=%d, RF_BWD=%d", motor_lf_fwd, motor_lf_bwd, motor_rf_fwd, motor_rf_bwd);
}

CarController::CarController(const std::string& command) : command(command)
{
    MotorInit();
    auto &mcp_server = McpServer::GetInstance();

    mcp_server.AddTool("self.car.car_control", "控制小车移动。具体动作为：\n"
        "forward: 小车前进\nbackward: 小车后退\nleft: 小车左转\nright: 小车右转\nstop: 小车停止", 
        PropertyList({Property("command",kPropertyTypeString)}), [this](const PropertyList &properties) -> ReturnValue {
        const std::string& command=properties["command"].value<std::string>();
        std::string result=CarControl(command);
        this->log_eagle();
        return result;
    });
}

std::string CarController::CarControl(const std::string& cmd){
    if(cmd == "forward"){
        gpio_set_level(motor_lf_fwd,1);  // 左前轮正转
        gpio_set_level(motor_lf_bwd,0);
        gpio_set_level(motor_rf_fwd,1);  // 右前轮正转
        gpio_set_level(motor_rf_bwd,0);            
        return "小车正在前进"; 
    }else if(cmd == "backward"){
        gpio_set_level(motor_lf_fwd,0);  // 左前轮反转
        gpio_set_level(motor_lf_bwd,1);
        gpio_set_level(motor_rf_fwd,0);  // 右前轮反转
        gpio_set_level(motor_rf_bwd,1);            
        return "小车正在后退"; 
    }else if(cmd == "left"){
        gpio_set_level(motor_lf_fwd,0);  // 左前轮反转
        gpio_set_level(motor_lf_bwd,1);
        gpio_set_level(motor_rf_fwd,1);  // 右前轮反转
        gpio_set_level(motor_rf_bwd,0);               
        return "小车正在左转"; 
    }else if(cmd == "right" ) {
        gpio_set_level(motor_lf_fwd,1);  // 左前轮反转
        gpio_set_level(motor_lf_bwd,0);
        gpio_set_level(motor_rf_fwd,0);  // 右前轮反转
        gpio_set_level(motor_rf_bwd,1);
        return "小车正在右转"; 
    }else if(cmd == "stop") {
        gpio_set_level(motor_lf_fwd,0);  
        gpio_set_level(motor_lf_bwd,0);
        gpio_set_level(motor_rf_fwd,0);  
        gpio_set_level(motor_rf_bwd,0);       
        return "小车停止" ;
    }
    return "未知状态";
}




/**
使用 openocd 和 gdb 命令行调试程序的步骤：

# 1️⃣ 启动 OpenOCD
openocd -f board/esp32s3-builtin.cfg

# 2️⃣ 打开另一个终端，进入工程目录
cd E:\Document\Software\Program\C\xiaozhi-esp32

# 3️⃣ 启动 GDB
xtensa-esp32s3-elf-gdb build/xiaozhi.elf


进入 GDB 后输入命令👇：
(gdb) target remote :3333          # 连接 OpenOCD
(gdb) monitor reset halt           # 复位芯片并暂停
(gdb) break app_main               # 设置断点
(gdb) continue                     # 运行程序
(gdb) print my_variable            # 查看变量
(gdb) next                         # 单步执行
(gdb) backtrace                    # 查看调用栈
(gdb) info threads                 # 查看 FreeRTOS 任务
(gdb) detach                       # 结束调试
(gdb) quit                         # 退出 GDB

🧰 六、GDB 的常用命令汇总表
命令	功能
target remote :3333	连接 OpenOCD 服务器
break <函数名/行号>	设置断点
delete <编号>	删除断点
continue	运行程序直到断点
next	单步执行（不进入函数）
step	单步执行（进入函数）
finish	运行到当前函数返回
print <变量>	打印变量值
set var <变量>=<值>	修改变量值
info locals	查看当前函数的局部变量
backtrace	查看调用堆栈
info registers	查看CPU寄存器
x/<格式> <地址>	查看内存内容，如 x/4x 0x3ffb0000
quit	退出 GDB

**/
        