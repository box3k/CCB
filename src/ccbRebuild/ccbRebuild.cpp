#include "ccbRebuild.h"
#include "basic.h"
#include "ccbClean.h"
#include "ccbBuild.h"

#include <iostream>

int ccbRebuild(const Arg& arg_){
    fs::path projRootPath = getProjRootPath();
    fs::path currentPath = fs::current_path();
    ini::Config config = getCcbConfig();
    ini::Config globalConfig = getGlobalConfig();
    if(arg_.hasOption("d")||arg_.hasOption("debug") 
    || arg_.hasOption("r")||arg_.hasOption("release")){
        int cleanReturn = ccbClean(arg_);
        if(cleanReturn != 0){
            std::cout << "ccb rebuild：clean 失败\n";
            return cleanReturn;
        }
        int buildReturn = ccbBuild(arg_);
        if(buildReturn != 0){
            std::cout << "ccb rebuild：build 失败\n";
            return buildReturn;
        }


        return 0;
    }
    
    std::cout << "用法：\n";
    std::cout << "  ccb rebuild --release/-r/--debug/-d\n";
    std::cout << "  在build目录中重新进行构建，并在设定目录中重新生成目标二进制文件\n";
    std::cout << "  必须输入一个构建选项\n";

    return -1;
}
