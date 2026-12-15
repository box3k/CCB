#include "ccbNew.h"
#include "basic.h"

#include <fstream>
#include <filesystem>
#include <iostream>

//ccb new生成新文件
int ccbNew(const Arg& arg_){
    if(arg_.params().size() <= 1){
        std::cout << "ccb new <file>\n";
        std::cout << "新建源码文件，同时纳入ccb追踪\n";
        std::cout << "支持文件类型：.h/,hpp/.c/.cpp\n";
        return 0;
    }
    fs::path projRootPath = getProjRootPath();
    fs::path currentPath = fs::current_path();
    ini::Config config = getCcbConfig();
    std::ofstream fout;

    if(projRootPath == ""){
        std::cout << "这不是一个ccb项目\n";
        return -1;
    }
    if(isBase(currentPath, projRootPath / "src") == false 
    && currentPath != projRootPath / "src"){
        std::cout << "创建文件失败：不在src目录中\n";
        return -1;
    }
    //循环处理所有参数
    for(size_t i = 1; i < arg_.params().size(); ++i){
        fs::path newFile = arg_.params()[i];
        fs::path ext = newFile.extension();
        newFile = fs::absolute(newFile).lexically_normal();
        if(fs::exists(newFile.parent_path()) == false){
            std::cout << "创建文件失败：无效的路径\n";
            return -1;
        }
        if(fs::exists(newFile.parent_path()) && fs::is_directory(newFile.parent_path()) == false){
            std::cout << "创建文件失败：路径为文件名\n";
            return -1;
        }
        if(fs::exists(newFile)){
            std::cout << "创建文件失败：文件已存在或存在同名目录\n";
            return -1;   
        }
        if(ext != ".c" && ext != ".h" && ext != ".cpp" && ext != ".hpp"){
            std::cout << "创建文件失败：不支持的文件类型\n";
            return -1;
        }
        fout.open(newFile);
        if(fout.is_open() == false){
            std::cout << "创建文件失败\n";
            return -1;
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
        return -1;
    }
    fout << config.toString() << "\n";
    fout.close();
    std::cout << "已追踪创建的文件\n";
    
    return 0;
    
}


