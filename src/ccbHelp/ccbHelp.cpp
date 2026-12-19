#include "ccbHelp.h"
#include <iostream>

// --help输出
int ccbHelp(const Arg& arg_){
    (void)arg_;
    std::cout << "\n\tccb - Clean C Builder\n";
    std::cout << "命令：\n";
    std::cout << "  ccb init\t项目初始化\n";
    std::cout << "  ccb new\t新建源码文件\n";
    std::cout << "  ccb build\t构建项目\n";
    std::cout << "  ccb rebuild\t重新构建项目\n";
    std::cout << "  ccb run\t构建并运行\n";
    std::cout << "  ccb clean\t清除构建文件\n";
    std::cout << "  ccb check\t递归检查项目目录与配置匹配情况\n";
    std::cout << "  ccb update\t刷新compile_commands.json\n";
    std::cout << "  ccb check\t检查源码文件追踪情况\n";
    std::cout << "  ccb auto\t自动运行\n";

    std::cout << "\n使用\"--help\" 查看命令具体帮助\n\n";

    return 0;
}

