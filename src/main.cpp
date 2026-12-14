#include "arg.h"
#include "ini.h"
#include "basic.h"

#include <string>
#include <fstream>
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;


// --help输出
void help(void){
    std::cout << "\n\tccb - Clean C Builder\n";
    std::cout << "命令：\n";
    std::cout << "  ccb init\t项目初始化\n";
    std::cout << "  ccb new\t新建源码文件\n";
    std::cout << "  ccb update\t刷新compile_commands.json\n";
    std::cout << "  ccb check\t检查源码文件追踪情况\n";

    std::cout << "\n使用\"--help\" 查看命令具体帮助\n\n";
}

// ccb init
void ccbInit(const Arg& arg_){
    if(arg_.hasOption("help")){
        std::cout << "在空目录中使用，初始化一个ccb项目\n";
        return;
    }

    fs::path currentPath = fs::current_path();
    fs::path rootPath = getProjRootPath();
    if(rootPath != ""){
        std::cout << "初始化失败：已在项目目录中\n";
        return;
    }
    if(fs::is_empty(currentPath) == false){
        std::cout << "初始化失败：非空目录\n";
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
    config["project"]["projectName"] = currentPath.filename();
    config["project"]["language"] = "cpp";
    config["project"]["warnningLevel"] = "1";
    config["project"]["clangPath"] = "auto";
    config["project"]["target"] = fs::path("target") / currentPath.filename();

    config["src"]["main.cpp"] = "enable";
    fout << config.toString() << "\n";
    fout.close();
    
    std::cout << "· 创建src目录\n";
    if(fs::create_directories(currentPath / "src") == false){
        std::cout << "创建src目录失败\n";
        return;
    }
    std::cout << "· 创建main.cpp\n";
    fout.open(currentPath / "src" / "main.cpp");
    if(fout.is_open() == false){
        std::cout << "创建main.cpp失败\n";
        return;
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
}

//ccb new生成新文件
void ccbNew(const Arg& arg_){
    if(arg_.params().size() <= 1){
        std::cout << "ccb new <file>\n";
        std::cout << "新建源码文件，同时纳入ccb追踪\n";
        std::cout << "支持文件类型：.h/,hpp/.c/.cpp\n";
        return;
    }
    fs::path projRootPath = getProjRootPath();
    fs::path currentPath = fs::current_path();
    ini::Config config = getCcbConfig();
    std::ofstream fout;

    if(projRootPath == ""){
        std::cout << "这不是一个ccb项目\n";
        return;
    }
    if(isBase(currentPath, projRootPath / "src") == false 
    && currentPath != projRootPath / "src"){
        std::cout << "创建文件失败：不在src目录中\n";
        return;
    }
    //循环处理所有参数
    for(size_t i = 1; i < arg_.params().size(); ++i){
        fs::path newFile = arg_.params()[i];
        fs::path ext = newFile.extension();
        newFile = fs::absolute(newFile).lexically_normal();
        if(fs::exists(newFile.parent_path()) == false){
            std::cout << "创建文件失败：无效的路径\n";
            return;
        }
        if(fs::exists(newFile.parent_path()) && fs::is_directory(newFile.parent_path()) == false){
            std::cout << "创建文件失败：路径为文件名\n";
            return;
        }
        if(fs::exists(newFile)){
            std::cout << "创建文件失败：文件已存在或存在同名目录\n";
            return;   
        }
        if(ext != ".c" && ext != ".h" && ext != ".cpp" && ext != ".hpp"){
            std::cout << "创建文件失败：不支持的文件类型\n";
            return;
        }
        fout.open(newFile);
        if(fout.is_open() == false){
            std::cout << "创建文件失败\n";
            return;
        }

        if(ext == ".h" || ext == ".hpp"){
            //注入头文件守卫
            std::string headerProtecter = fs::relative(newFile, projRootPath / "src");
            for(char& c : headerProtecter){
                c = std::toupper(static_cast<unsigned char>(c));
                if(c == '/' || c == '.')c = '_';
            }
            fout << "#ifndef " << headerProtecter << "\n";
            fout << "#define " << headerProtecter << "\n\n\n";
            fout << "#endif\n";

            config["includePath"][fs::relative(newFile, projRootPath).parent_path()] = "enable";
        }
        else{
            config["src"][fs::relative(newFile, projRootPath)] = "enable";
        }
        fout.close();
        fout << config.toString() << "\n";
        fout.close();
        std::cout << "已创建" << newFile.filename() << "\n";
    }
    fout.open(projRootPath/ CONFIG_FILE_NAME);
    if(fout.is_open() == false){
        std::cout << "打开配置文件失败\n";
        return;
    }
    fout << config.toString() << "\n";
    fout.close();
    std::cout << "已追踪创建的文件\n";

    
}

//ccb build
void ccbBuild(const Arg& arg_){
    fs::path projRootPath = getProjRootPath();
    fs::path currentPath = fs::current_path();
    ini::Config config = getCcbConfig();
    //debug构建
    if(arg_.hasOption("d")||arg_.hasOption("debug")){
        if(arg_.hasOption("r") || arg_.hasOption("release")){
            std::cout << "请使用一个构建选项\n";
            return;
        }
        //拼编译命令
        std::vector<std::string> argv;
        argv.emplace_back("clang++");
        for(auto& p : config["src"].data()){
            if(p.second != "enable")continue;
            fs::path srcFile = projRootPath / "src/" / p.first;
            argv.emplace_back(srcFile.string());
        }
        argv.emplace_back("-o");
        argv.emplace_back(config["project"]["target"]);
        fs::path targetPath = config["project"]["target"];
        if(targetPath.has_parent_path() 
        && (fs::exists(targetPath.parent_path()) == false
          ||(fs::exists(targetPath.parent_path()) && fs::is_directory(targetPath.parent_path()) == false
        ))){
            fs::create_directories(projRootPath / targetPath.parent_path());
        }
        runExe("/usr/bin/clang++", argv);
        return;
    }
    //release构建
    if(arg_.hasOption("r")||arg_.hasOption("release")){
        return;
    }
    std::cout << "用法：\n";
    std::cout << "  ccb build --release/-r/--debug/-d\n";
    std::cout << "  在build目录中进行构建，并在设定目录中生成目标二进制文件\n";
    std::cout << "  必须输入一个构建选项\n";
    return;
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
    //ccb build
    if(arg.params()[0] == "build"){
        ccbBuild(arg);   
        return 0;
    }

    //彩蛋
    if(arg.params()[0] == "ccb"){
        std::cout << "\n\t哇袄\n\n";
        return 0;
    }
    std::cout << "ccb：未知命令\n";
    
    return 0;
}
