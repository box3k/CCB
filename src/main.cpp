#include "arg.h"
#include "basic.h"

#include "ccbBuild.h"
#include "ccbNew.h"
#include "ccbInit.h"
#include "ccbHelp.h"
#include "ccbRun.h"
#include "ccbCheck.h"
#include "ccbUpdate.h"
#include "ccbAuto.h"
#include "ccbClean.h"
#include "ccbRebuild.h"

#include <string>
#include <iostream>



//只用于分发命令
int main(int argc, char** argv) {
    Arg arg(argc, argv);
    //ccb --version
    if((arg.params().empty() && arg.hasOption("version"))){ 
        std::cout << "ccb - Clean C Builder\n";
        std::cout << "version " << VERSION << "\n";
        return 0;
    }

    //ccb --help
    if(arg.params().empty() && (arg.options().size() || arg.hasOption("help"))){
        return ccbHelp(arg);
    }

    //检查全局配置环境
    if(checkGlobalEnv() == false){
        return -1;
    }
    
    //无参数检验
    if(arg.params().empty()){
        std::cout << "ccb：无输入。请使用\"--help\" 查看帮助\n";
        return 0;
    }

    //ccb init
    if(arg.params()[0] == "init"){
        return ccbInit(arg);
    }

    //彩蛋
    if(arg.params()[0] == "ccb"){
        std::cout << "\n\t哇袄\n\n";
        return 0;
    }

    //检查项目配置环境
    if(checkProjEnv() == false){
        return -1;
    }

    //ccb new
    if(arg.params()[0] == "new"){
        return ccbNew(arg);       
    }
    //ccb build
    if(arg.params()[0] == "build"){
        return ccbBuild(arg);   
    }

    //ccb run
    if(arg.params()[0] == "run"){
        return ccbRun(arg);   
    }
    
    //ccb check
    if(arg.params()[0] == "check"){
        return ccbCheck(arg);;
    }

    //ccb update
    if(arg.params()[0] == "update"){
        return ccbUpdate(arg);
    }

    //ccb auto
    if(arg.params()[0] == "auto"){
        return ccbAuto(arg);
    }

    //ccb clean
    if(arg.params()[0] == "clean"){
        return ccbClean(arg);
    }

    //ccb rebuild
    if(arg.params()[0] == "rebuild"){
        return ccbRebuild(arg);
    }

    std::cout << "ccb：未知命令\"" << arg.params()[0] << "\"。请使用\"--help\" 查看帮助\n";
    
    return 0;
}
