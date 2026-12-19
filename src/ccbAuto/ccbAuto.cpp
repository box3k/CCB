#include "ccbAuto.h"
#include "basic.h"
#include "ccbCheck.h"
#include "ccbUpdate.h"
#include "ccbBuild.h"
#include "ccbRun.h"
#include "ccbRebuild.h"

#include <iostream>



int ccbAuto(const Arg& arg_){
    fs::path projRootPath = getProjRootPath();
    fs::path currentPath = fs::current_path();
    ini::Config config = getCcbConfig();
    ini::Config globalConfig = getGlobalConfig();
    // 如果选项不为空
    if(arg_.options().size() > 0){
        // 选项合法
        if(isStringInList(arg_.options()[0], 
                    {"check", "update", "build", "rebuild", "run"})){
            std::cout << "> check\n";
            int checkReturn = 
                ccbCheck({arg_.appName(), 
                        {"check", "--add", "--clear"}});
            if(checkReturn != 0){
                std::cout << "ccb auto --check 失败\n";
                return checkReturn;
            }
            if(arg_.options()[0] == "check")return 0;
            std::cout << "\n> update\n";
            int updateReturn = 
                ccbUpdate({arg_.appName(), {"update"}});
            if(updateReturn != 0){
                std::cout << "ccb auto --update 失败\n";
                return updateReturn;
            }
            if(arg_.options()[0] == "update")return 0;

            if(arg_.options()[0] == "build"){
                std::cout << "\n> build\n";
                int buildReturn = 
                    ccbBuild({arg_.appName(), {"build", "--release"}});
                if(buildReturn != 0){
                    std::cout << "ccb auto --build 失败\n";
                    return buildReturn;
                }
                return 0;
            }
            else if(arg_.options()[0] == "rebuild"){
                std::cout << "\n> rebuild\n";
                int rebuildReturn = 
                    ccbRebuild({arg_.appName(), {"build", "--release"}});
                if(rebuildReturn != 0){
                    std::cout << "ccb auto --build 失败\n";
                    return rebuildReturn;
                }
                return 0;

            }
            else if(arg_.options()[0] == "run"){
                std::cout << "\n> run\n";
                std::vector<std::string> runArgv = {"run", "--release"};
                if(arg_.hasForward()){
                    runArgv.emplace_back("--");
                    for(const auto& s : arg_.forward().argv()){
                        runArgv.emplace_back(s);
                    }
                }
                int runReturn = 
                    ccbRun({arg_.appName(), runArgv});
                if(runReturn != 0){
                    std::cout << "ccb auto --run 失败\n";
                    return runReturn;
                }
            }
            return 0;
        }
        //未知选项
        else{
            std::cout << "ccb auto：未知选项\n";
            return -1;
        }
    }


    std::cout << "用法：\n";
    std::cout << "  ccb auto --check/--update/--build/--rebuild/--run\n";
    std::cout << "  等效于按顺序依次执行：\n";
    std::cout << "  1.ccb check --add --clear\n";
    std::cout << "  2.ccb update\n";
    std::cout << "  3.ccb build --release / ccb rebuild --release / ccb run --release\n";
    std::cout << "  自动执行将停止于选项设定，至少输入一个选项\n";
    std::cout << "  run选项接收-- 转发参数\n";
    return 0;
}
