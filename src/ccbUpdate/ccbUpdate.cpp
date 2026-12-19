#include "ccbUpdate.h"
#include "basic.h"
#include <iostream>

int ccbUpdate(const Arg& arg_){
    fs::path projRootPath = getProjRootPath();
    fs::path currentPath = fs::current_path();
    ini::Config config = getCcbConfig();
    ini::Config globalConfig = getGlobalConfig();
    if(arg_.hasOption("help")){
        std::cout << "将ccb.config 构建配置更新到compile_commands.json\n";
        return 0;
    }
    auto clangArgv = makeClangArgv();
    //compile_commands.json生成
    clangArgv.emplace_back("-MJ");
    clangArgv.emplace_back(absolutePath("compile_commands.json"));
    
    clangArgv.emplace_back("-fsyntax-only");
    if(runExe(globalConfig["global"]["clang++"], clangArgv) != 0){
        std::cout << "更新compile_commands.json 失败\n";
        return -1;
    }
    else{
        std::cout << "更新compile_commands.json 成功\n";
        return 0;
    }
    
}
