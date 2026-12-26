/**
 * 作者：钰珠AIOT
 * 时间：2025.7.24
 * 版本：v1.0
 * 功能：通过语音控制智能小车前进、后退、左转、右转
 */

#ifndef CAR_CONTROLLER_H
#define CAR_CONTROLLER_H
#include <soc/gpio_num.h>
#include <esp_log.h>
#include "mcp_server.h"

class CarController
{
private:
    std::string command="stop";
    static constexpr gpio_num_t motor_lf_fwd = GPIO_NUM_2; // 左前轮引脚1
    static constexpr gpio_num_t motor_lf_bwd = GPIO_NUM_8; // 左前轮引脚2
    static constexpr gpio_num_t motor_rf_fwd = GPIO_NUM_17; // 右前轮引脚1
    static constexpr gpio_num_t motor_rf_bwd = GPIO_NUM_18; // 右前轮引脚2

    // 初始化直流电机的引脚
    void MotorInit();


public:
    void log_eagle();
    explicit CarController(const std::string& command= "stop") ;
    std::string CarControl(const std::string& cmd);
};

#endif //CAR_CONTROLLER_H

/**
使用 openocd 和 gdb 命令行调试程序的步骤：

# 1️⃣ 启动 OpenOCD
以管理员的权限运行idf,然后：
cd E:\Develop\Software\IOT\esp-idf\Espressif\frameworks\esp-idf-v5.4.1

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
        