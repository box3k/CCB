#include "ccbClean.h"
#include "basic.h"

#include <iostream>
#include <filesystem>


int ccbClean(const Arg& arg_){
    fs::path projRootPath = getProjRootPath();

    if(arg_.hasOption("help")){
        std::cout << "用于递归删除target与build目录\n";
        return 0;
    }
    
    fs::remove_all(projRootPath / "target");
    fs::remove_all(projRootPath / "build");
    std::cout << "已清理构建产物与目标二进制文件\n";
    
    return 0;
}
