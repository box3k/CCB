#include "arg.h"
#include "ini.h"

#include <string>
#include <fstream>
#include <iostream>
#include <filesystem>

namespace sf = std::filesystem;

constexpr std::string VERSION = "0.0.1";
constexpr std::string CONFIG_FILE_NAME = "ccb.config";

//递归向上查找项目根目录
sf::path getProjRootPath(){ 
    sf::path currentPath = sf::current_path();
    while(currentPath != currentPath.root_path()){
        auto config = currentPath / CONFIG_FILE_NAME;
        if(sf::exists(config) && sf::is_regular_file(config)){
            return currentPath;
        }
        currentPath = currentPath.parent_path();
    }
    return "";
}

// --help输出
void help(void){
    std::cout << "\n\tccb - Clean C Builder\n";
    std::cout << "命令：\n";
    std::cout << "  ccb init\t项目初始化\n";
    std::cout << "  ccb new\t新建源码文件\n";
    std::cout << "  ccb update\t刷新compile_commands.json\n";
    std::cout << "  ccb check\t检查源码文件追踪情况\n";

    std::cout << "使用--help 查看命令详情\n\n";
}

// ccb init
void ccbInit(const Arg& arg_){
    (void)arg_;
    sf::path currentPath = sf::current_path();
    sf::path rootPath = getProjRootPath();
    if(rootPath != ""){
        std::cout << "已在项目目录中：" << rootPath << "\n";
        return;
    }
    if(sf::is_empty(currentPath) == false){
        std::cout << "非空目录\n";
        return;
    }
    std::ofstream fout;

    std::cout << "· 创建ccb.config\n";
    fout.open(currentPath / CONFIG_FILE_NAME);
    if(fout.is_open() == false){
        std::cout << "创建ccb.config失败\n";
        return;
    }
    //写入初始化配置
    ini::Config config;
    config["project"]["projectName"] = currentPath;
    config["project"]["language"] = "cpp";
    config["project"]["warnningLevel"] = "1";
    config["project"]["clangPath"] = "auto";
    config["project"]["targetPath"] = "target";
    config["project"]["targetName"] = currentPath;
    fout << "#ccb项目配置\n";
    fout << config.toString() << "\n";
    fout.close();
    
    std::cout << "· 创建src目录\n";
    if(sf::create_directories(currentPath / "src") == false){
        std::cout << "创建src目录失败\n";
        return;
    }
    std::cout << "· 创建main.cpp\n";
    fout.open(currentPath / "src" / "main.cpp");
    if(fout.is_open() == false){
        std::cout << "创建main.cpp失败\n";
        return;
    }
    fout <<
R"(#include <iostream>

int main(void){
    std::cout << "hello world!\n";

    return 0;
}
)";
    fout.close();

    std::cout << "项目初始化完成\n";
}

//ccb new
void ccbNew(const Arg& arg_){
    if(arg_.hasOption("help") || arg_.params().size() <= 1){
        std::cout << "ccb new <file>\n";
        std::cout << "新建源码文件，同时纳入ccb追踪\n";
        std::cout << "支持文件类型：.h/,hpp/.c/.cpp\n";
        return;
    }
    for(size_t i = 1; i < arg_.params().size(); ++i){
        sf::path newFile = arg_.params()[i];
        sf::path ext = newFile.extension();
        if(newFile.root_path() == "")newFile = sf::current_path() / newFile;
        std::ofstream fout;
        
        if(ext == ".h" || ext == ".hpp"){
            
            continue;
        }
        if(ext == ".cpp"){

            continue;
        }
        if(ext == ".c"){

            continue;
        }
        std::cout << "不支持的文件类型：" << ext << "\n";
    }

    
}

//只用于分发命令
int main(int argc, char** argv) {
    Arg arg(argc, argv);
    if(argc <= 1){  //无参数
        help();
        return 0;
    }
    //ccb --help
    if(arg.params().empty() && arg.hasOption("help")){
        help();
        return 0;
    }
    //ccb --version
    if(arg.params().empty() && arg.hasOption("version")){
        std::cout << "ccb - Clean C Builder\n";
        std::cout << "version " << VERSION << "\n";
        return 0;
    }
    //ccb init
    if(arg.params()[0] == "init"){
        ccbInit(arg);
        return 0;
    }
    //ccb new
    if(arg.params()[0] == "new"){
        ccbNew(arg);       
        return 0;
    }

    

    return 0;
}
