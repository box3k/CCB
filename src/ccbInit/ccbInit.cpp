#include "ccbInit.h"
#include "basic.h"

#include <fstream>
#include <iostream>


// ccb init
int ccbInit(const Arg& arg_){
    if(arg_.hasOption("help")){
        std::cout << "在空目录中使用，初始化一个ccb项目\n";
        return -1;
    }

    fs::path currentPath = fs::current_path();
    fs::path rootPath = getProjRootPath();
    if(rootPath != ""){
        std::cout << "初始化失败：已在项目目录中\n";
        return -1;
    }
    if(fs::is_empty(currentPath) == false){
        std::cout << "初始化失败：非空目录\n";
        return -1;
    }
    std::ofstream fout;

    std::cout << "· 创建ccb.config\n";
    fout.open(currentPath / CONFIG_FILE_NAME);
    if(fout.is_open() == false){
        std::cout << "创建ccb.config失败\n";
        return -1;
    }
    //写入初始化配置
    ini::Config config;
    config["project"]["language"] = "cpp";
    config["project"]["target"] = fs::path("target") / currentPath.filename();

    config["src"]["main.cpp"] = "enable";
    fout << config.toString() << "\n";
    fout.close();
    
    std::cout << "· 创建src目录\n";
    if(fs::create_directories(currentPath / "src") == false){
        std::cout << "创建src目录失败\n";
        return -1;
    }
    std::cout << "· 创建main.cpp\n";
    fout.open(currentPath / "src" / "main.cpp");
    if(fout.is_open() == false){
        std::cout << "创建main.cpp失败\n";
        return -1;
    }
    //写入初始程序
    fout <<
R"(#include <iostream>

int main(void){
    std::cout << "hello world!\n";

    return 0;
}
)";
    fout.close();

    std::cout << "项目初始化完成\n";
    return 0;
}
