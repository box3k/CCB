#include "arg.h"
#include "basic.h"
#include "ccbBuild.h"
#include "ccbNew.h"
#include "ccbInit.h"
#include "ccbHelp.h"

#include <string>
#include <iostream>



//只用于分发命令
int main(int argc, char** argv) {
    Arg arg(argc, argv);
    if(argc <= 1){  //无参数
        return ccbHelp(arg);
    }
    //ccb --help
    if(arg.params().empty() && arg.hasOption("help")){
        return ccbHelp(arg);
    }
    //ccb --version
    if(arg.params().empty() && arg.hasOption("version")){
        std::cout << "ccb - Clean C Builder\n";
        std::cout << "version " << VERSION << "\n";
        return 0;
    }
    
    //检查配置环境
    if(checkEnv() == false){
        return -1;
    }

    //ccb init
    if(arg.params()[0] == "init"){
        return ccbInit(arg);
    }
    //ccb new
    if(arg.params()[0] == "new"){
        return ccbNew(arg);       
    }
    //ccb build
    if(arg.params()[0] == "build"){
        return ccbBuild(arg);   
    }

    //彩蛋
    if(arg.params()[0] == "ccb"){
        std::cout << "\n\t哇袄\n\n";
        return 0;
    }
    std::cout << "ccb：未知命令\n";
    
    return 0;
}
