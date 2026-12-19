#include "ccbUpdate.h"
#include "json.h"
#include "basic.h"

#include <fstream>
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
    
    js::JsonNode compxx_json = makeBuildPlan();

    std::ofstream fout;
    fout.open(projRootPath / "compile_commands.json");
    if(fout.is_open() == false){
        std::cout << "打开compile_commands.json 失败\n";
        return -1;
    }
    fout << compxx_json.parseToString() << "\n";
    fout.close();

    std::cout << "已刷新compile_commands.json\n";

    return 0;

    
}
