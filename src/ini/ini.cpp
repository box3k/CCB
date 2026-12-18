#include "ini.h"

#include <string>
#include <cctype>

namespace ini {

    //是否为空字符
    static bool isSpace(char c){
        if(c == ' ' || c == '\t' || c == '\r')return true;
        return false;
    }

    //字符合法
    static bool charOk(char c){
        if(c == '=')return false;
        if(c == '[' || c == ']')return false;
        if(c == '\n')return false;
        return true;
    }
    
    //去除字符串首尾空白
    static std::string trim(const std::string& str){
        const auto begin = str.find_first_not_of(" \t\r\n");
        const auto end = str.find_last_not_of(" \t\r\n");
        if(begin == std::string::npos)return "";
        return str.substr(begin, end - begin + 1);
    }

    //获取值
    std::string& Section::operator[](std::string key_){
        key_ = trim(key_);
        for(auto& p : m_pairs){
            if(p.first == key_)return p.second;
        }
        m_pairs.emplace_back(std::pair<std::string, std::string>{key_, ""});
        return m_pairs.back().second;
    }

    std::string Section::toString(void)const{
        std::string result;
        for(const auto& p : m_pairs){
            if(p.first.empty() == true)continue;
            result += p.first+ " = " + p.second + "\n";
        }
        return result;
    }

    const std::vector<std::pair<std::string,std::string>>& Section::data(void){
        return m_pairs;
    }
 

    //获取节
    Section& Config::operator[](std::string sectionName_){
        sectionName_ = trim(sectionName_);
        if(sectionName_.empty())return m_globalSection;
        for(auto& p : m_sections){
            //有则直接返回
            if(p.first == sectionName_)return p.second; 
        }
        //没有则新建再返回
        m_sections.emplace_back(std::pair<std::string, Section>{sectionName_, {}});
        return m_sections.back().second;
    }

    //删除key
    void Section::remove(const std::string& key_){
        for(size_t i = 0; i < m_pairs.size(); ++i){
            if(m_pairs[i].first == key_){
                m_pairs.erase(m_pairs.begin() + i);
                break;
            }
        }
    }
    
    //序列化为字符串
    std::string Config::toString(void)const{
        std::string result;
        result += m_globalSection.toString();
        for(auto& p : m_sections){
            result += "\n[" +p.first + "]\n\n";
            result += p.second.toString();
        }
        return result;
    }
    
    //从字符串构造
    Config Config::fromString(const std::string &text_){
        Config result;
        int step = 0;   //[sec]\nkey = value #annotation
        std::string sectionTemp, keyTemp, valueTemp;
        auto error = [&](const std::string& msg){
            throw IniParseError("Parse ini failed: " + msg);
        };
        for(size_t i = 0; i < text_.length(); ++i){
            bool lineEnd = (i+1 == text_.length() || text_[i+1] == '\n');
            const char c = text_[i];        //当前字符
            switch(step){
                case 0: //head line
                    if(isSpace(c) || c == '\n')break;   //忽略空字符

                    if(c == '['){                       //进入节解析
                        //to section parse
                        if(lineEnd)error("invalid section.");
                        sectionTemp.clear();
                        step = 3;
                        break;
                    }
                    if(c == ';' || c == '#'){           //进入注释
                        step = 4;        //注释
                        break;
                    }
                    step = 1;                           //穿透进入key

                case 1: //key
                    if(charOk(c)){
                        if(lineEnd) error("invalid key.");
                        keyTemp += c;
                    }
                    else if(c == '='){
                        if(keyTemp.empty())error("empty key.");
                        if(lineEnd) step = 0;
                        else step = 2;
                    }
                    else error("invalid key.");
                    break;
                case 2: //value
                    if(charOk(c)){ 
                        valueTemp += c;
                        if(lineEnd) step = 0;               //行末进入下一行
                    }
                    else error("invalid value.");
                    break;
                case 3: //section
                    if(charOk(c)){
                        sectionTemp += static_cast<unsigned char>(c);
                        if(lineEnd)error("invalid section.");
                    }
                    else if(c == ']'){
                        step = 0;
                    }
                    else error("invalid section.");
                    break;
                case 4: //annotation
                    if(lineEnd) step = 0;               //行末进入下一行
                    break;
                default:
                    break;
            }
            //save
            if(lineEnd){
                sectionTemp = trim(sectionTemp);
                keyTemp = trim(keyTemp);
                valueTemp = trim(valueTemp);
                //key有效才保存
                if(keyTemp.empty() == false)
                    result[sectionTemp][keyTemp] = valueTemp;
                keyTemp.clear();
                valueTemp.clear();
            }


        }

        return result;
    }
    //删除
    void Config::remove(const std::string& section_, const std::string& key_){
        (*this)[section_].remove(key_);       
    }
}
