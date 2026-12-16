#include "ccbCheck.h"
#include "basic.h"
#include "ini.h"

#include <filesystem>


int ccbCheck(const Arg& arg_){
    fs::path projRootPath = getProjRootPath();
    ini::Config config = getCcbConfig();
    ini::Config globalConfig = getGlobalConfig();
    
    //递归遍历src
    for(const auto& entry : fs::recursive_directory_iterator(projRootPath / "src")){
        fs::path filePath = entry.path();
        // 不是合法类型则直接跳过
        if(isStringInList(filePath.extension(), CODE_FILE_TYPE) == false){
            continue;
        }
        //否则进行判断
        std::string file = fs::relative(filePath, projRootPath);   //相对于项目根目录的路径
        std::string ext = filePath.extension(); //文件扩展名

        if(ext == ".c" || ext == ".cpp"){
            
        }
        else if(ext == ".h" || ext == ".hpp"){

        }
    }

    return -1;
}

