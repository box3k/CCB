#include "ccbBuild.h"
#include "basic.h"

#include <iostream>
#include <filesystem>



//ccb build
int ccbBuild(const Arg& arg_){
    fs::path projRootPath = getProjRootPath();
    ini::Config config = getCcbConfig();
    ini::Config globalConfig = getGlobalConfig();
    js::JsonNode buildPlan = makeBuildPlan();
    std::vector<std::string> linkArgv = {globalConfig["global"]["clang++"]};

    // 构建
    if(arg_.hasOption("d") || arg_.hasOption("debug") 
    || arg_.hasOption("r") || arg_.hasOption("release")){

        for(const auto& node :buildPlan.asArray()){
            // 检查目录
            fs::path buildPath = fs::path{node.asObject().at("file").asString()};
            std::string fileName = buildPath.replace_extension(".o").filename();
            buildPath = buildPath.parent_path();
            if(isBase(buildPath, projRootPath) == false && buildPath != projRootPath){
                std::cout << "构建失败：构建路径不在项目根目录内 " << buildPath << "\n";
                return -1;
            }
            if(arg_.hasOption("d") || arg_.hasOption("debug")){
                buildPath = projRootPath / "build/debug" / fs::relative(buildPath, projRootPath);
            }
            else{
                buildPath = projRootPath / "build/release" / fs::relative(buildPath, projRootPath);
            }
            //创建build目录
            if(fs::exists(buildPath) && fs::is_directory(buildPath) == false){
                std::cout << "构建失败：构建路径存在同名文件 " << buildPath << "\n";
                return -1;
            }
            else fs::create_directories(buildPath);
            
            //拼接命令
            auto& argArr = node.asObject().at("arguments").asArray();
            std::vector<std::string> argv;
            for(const auto& arg : argArr){
                argv.emplace_back(arg.asString());
            }
            //目标.o
            argv.emplace_back("-o");
            argv.emplace_back(buildPath / fileName);
            //目标.d
            argv.emplace_back("-MMD");
            argv.emplace_back("-MF");
            argv.emplace_back(buildPath / (fileName + ".d"));

            if(arg_.hasOption("d") || arg_.hasOption("debug")){
            }
            else argv.emplace_back("-DNDEBUG", "-O2");
            std::cout << "正在编译 " << fs::relative(node.asObject().at("file").asString(), projRootPath) << "\n";
            if(runExe(globalConfig["global"]["clang++"], argv) != 0){
                std::cout << "编译失败\n";
                return -1;
            }
            linkArgv.emplace_back(buildPath / fileName);
        }
        linkArgv.emplace_back("-o");
        fs::path targetFile = projRootPath / config["project"]["target"];
        linkArgv.emplace_back(targetFile);
        fs::path targetPath = targetFile.parent_path();
        if(fs::exists(targetPath) && fs::is_directory(targetPath) == false){
            std::cout << "构建失败：目标路径存在同名文件 " << targetPath << "\n";
            return -1;
        }
        else{
            fs::create_directories(targetPath);
        }
        std::cout << "正在链接\n";
        if(runExe(globalConfig["global"]["clang++"], linkArgv) != 0){
            std::cout << "链接失败\n";
            return -1;
        }
        std::cout << "构建完成，目标文件 " << config["project"]["target"] << "\n";

        return 0;

    }


    std::cout << "用法：\n";
    std::cout << "  ccb build --release/-r/--debug/-d\n";
    std::cout << "  在build目录中进行构建，并在设定目录中生成目标二进制文件\n";
    std::cout << "  必须输入一个构建选项\n";
    std::cout << "  TODO：release/debug区分，以及编译警告等级配置尚未完成\n";
    return -1;
}
