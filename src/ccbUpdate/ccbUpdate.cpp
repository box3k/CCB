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

    //拼包含路径
    std::vector<std::string> includePaths;
    for(auto& p : config["includePath"].data()){
        if(p.second != "enable")continue;
        fs::path includePath = fs::relative(absolutePath(p.first), projRootPath);
        includePaths.emplace_back("-I" + includePath.string());
    }

    //compile_commands.json生成
    js::JsonNode compxx_json{"[]"};
    for(const auto& p :config["src"].data()){
        if(p.second != "enable")continue;
        js::JsonNode obj{"{}"};
        obj.asObject()["directory"] = js::JsonNode::fromValue(projRootPath.string());
        obj.asObject()["file"] = js::JsonNode::fromValue(p.first);
        std::string command = globalConfig["global"]["clang++"];
        command += " -std=" + config["project"]["cpp_std"];
        command += " -c " + p.first;
        for(const auto& s : includePaths){
            command += " " + s;
        }
        obj.asObject()["command"] = js::JsonNode::fromValue(command);
        compxx_json.asArray().emplace_back(obj);
    }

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
