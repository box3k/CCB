#ifndef INI_INI_H
#define INI_INI_H

#include <string>
#include <stdexcept>
#include <vector>

namespace ini {
    //ini解析错误
    class IniParseError: public std::runtime_error{
    public:
        IniParseError(const std::string& msg): std::runtime_error(msg){}
    };
    
    //节
    class Section{
    private:
        std::vector<std::pair<std::string,std::string>> m_pairs;
    public:
        //导出为字符串
        std::string toString(void);
        //读写  自动创建
        std::string& operator[](std::string key_);
        const std::vector<std::pair<std::string,std::string>>& data(void);
    };

    //ini对象
    class Config{
    private:
        // 节容器
        std::vector<std::pair<std::string, Section>> m_sections;
        Section m_globalSection;
    public:
        //工厂函数：从外部文本构造
        static Config fromString(const std::string& text_);
        //导出为字符串
        std::string toString(void);
        //获取节对象 空字符串视为全局
        Section& operator[](std::string sectionName_);
        

    };

}

#endif // INI_INI_H
