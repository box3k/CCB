#include "json.h"

#include <charconv>
#include <cmath>
#include <iterator>
#include <string>
#include <tuple>
#include <unordered_map>
#include <string_view>

namespace js {
    // 字符是否看作空
    static bool isSpace(char c){
        if(c == ' '
        || c == '\n'
        || c == '\t'
        || c == '\r'
        )   return true;
        return false;
    }
    // 前向声明
    auto toValue(std::string_view text_) ->  std::tuple<size_t, JsonNode::ValueType>;   //字符串转为节点值
    auto toNumber(std::string_view text_) -> std::tuple<size_t, double>;
    auto toString(std::string_view text_) -> std::tuple<size_t, std::string>;
    auto toBoolean(std::string_view text_) -> std::tuple<size_t, bool>;
    auto toNull(std::string_view text_) -> std::tuple<size_t, NullNode>;
    auto toObject(std::string_view text_) -> std::tuple<size_t, std::unordered_map<std::string, JsonNode>>;
    auto toArray(std::string_view text_) -> std::tuple<size_t, std::vector<JsonNode>>;


    // 直接解析到variant
    auto toValue(std::string_view text_) ->  std::tuple<size_t, JsonNode::ValueType> {
        size_t len;
        JsonNode::ValueType result;
        auto error = [](){
            throw JsonParseError("Invalid node.");
        };
        if(text_.empty() == true)error();
        if(text_[0] == '-' || (text_[0] >= '0' && text_[0] <= '9')){    //number
            std::tie(len, result) = toNumber(text_);
        }else if(text_[0] == '\"'){     //string
            std::tie(len ,result) = toString(text_);
        }else if(text_[0] == '{'){      //object
            std::tie(len ,result) = toObject(text_);
        }else if(text_[0] == '['){      //array
            std::tie(len ,result) = toArray(text_);
        }else if(text_[0] == 'f' || text_[0] == 't'){   //boolean
            std::tie(len ,result) = toBoolean(text_);
        }else if(text_[0] == 'n'){      //null
            std::tie(len ,result) = toNull(text_);
        }else error();
        return {len, result};
    }

    //number 数字
    auto toNumber(std::string_view text_) -> std::tuple<size_t, double>{
        bool numberReal = false;
        bool intMinus = false;      // 整数是否有负号
        double intFracPart = 0;     // 整数小数值
        bool expMinus = false;      // 指数是否有符号
        int expPart = 0;     //指数部分
        bool fracExist = false, fracReal = false;   // 小数存在/存在性验证
        bool expExist = false, expReal = false;     // 指数存在/存在性验证
        double fracScale = 1;       // 小数缩放值
        int step = 0;               //分析步骤
        size_t len = 0;                //整体字符长度
        auto error = [](){
            throw JsonParseError("Invalid Number");
        };
        auto result = [&]() -> double{
            if(fracExist != fracReal)error();
            if(expExist != expReal)error();
            if(numberReal == false)error();

            double number = intFracPart;
            if(intMinus == true)number = -number;
            number *= expMinus ? std::pow(10, -expPart) : std::pow(10, expPart);

            return number;
        };

        if(text_.empty())error();
        for(len = 0;len < text_.length(); ++len){
            const char c = text_[len];
            switch(step){
                case 0:     //int minus
                    step = 1;
                    if(c == '-'){
                        if(text_.length() <= 1)error();
                        intMinus = true;
                        break;
                    }
                case 1:     //int front
                    numberReal = true;
                    step = 2;
                    if(c < '0' || c > '9')error();
                    if(c == '0'
                    && len + 1 < text_.length()
                    && text_[len + 1] >= '0'
                    && text_[len + 1] <= '9')
                        error();
                case 2:     //intPart
                    if(c >= '0' && c <= '9'){
                        intFracPart *= 10;
                        intFracPart += c - '0';
                    }
                    else if(c == '.'){
                        step = 3;
                        fracExist = true;
                    }
                    else if(c == 'e' || c == 'E'){
                        step = 4;
                        expExist = true;
                    }
                    else if(c == ',' || c == ']' || c == '}' || isSpace(c) == true){
                        return {len, result()};
                    }
                    else error();
                    break;
                case 3:     //fracPart
                    if(c >= '0' && c <= '9'){
                        fracScale /= 10;
                        fracReal = true;
                        intFracPart += (c - '0') * fracScale;
                    }
                    else if(c == 'e' || c == 'E'){
                        step = 4;
                        expExist = true;
                    }
                    else if(c == ',' || c == ']' || c == '}' || isSpace(c) == true){
                        return {len, result()};
                    }
                    else error();
                    break;
                case 4:     //expMinus
                    step = 5;
                    if(c == '+')break;
                    if(c == '-'){
                        expMinus = true;
                        break;
                    }
                case 5:     //expPart
                    if(c >= '0' && c <= '9'){
                        expReal = true;
                        expPart *= 10;
                        expPart += c - '0';
                        if(expPart > 1000)expPart = 1000; //防止溢出 超过308result自动变inf
                    }
                    else if(c == ',' || c == ']' || c == '}' || isSpace(c) == true){
                        return {len, result()};
                    }
                    else error();
                    break;
                default:
                    break;
            }
        }
        return {len, result()};
    };
    
    //string 字符串
    auto toString(std::string_view text_) -> std::tuple<size_t, std::string>{
        size_t len = 0;
        std::string result;
        bool escape = false;    //转义
        auto error = [](){
            throw JsonParseError("Invalid string.");
        };

        if(text_.length() < 2)error();//最短为""空字符串
        if(text_[0] != '\"')error();

        //逐字符解析
        for(len = 1; len < text_.length(); ++len){
            const char c = text_[len];
            if(escape == false){
                if(c == '\\')escape = true;
                else if(c == '\"')return {len + 1, result};
                else if(static_cast<unsigned char>(c) < 0x20)error();
                else result += c;
            }else{
                escape = false;
                switch(c){
                    case '\"':  //  "
                        result += '\"';
                        break;
                    case '\\':  //  '\'
                        result += '\\';
                        break;
                    case '/':   //  /
                        result += '/';
                        break;
                    case 'b':   //  \b退格
                        result += '\b';
                        break;
                    case 'f':   //  \f 换页
                        result += '\f';
                        break;
                    case 'n':   //  \n换行
                        result += '\n';
                        break;
                    case 'r':   //  \r回车
                        result += '\r';
                        break;
                    case 't':   //  \t tab
                        result += '\t';
                        break;
                    default:
                        error();
                        break;
                }
            }
            
        }
        error();
        return {0, {}};
    };
    
    //boolean 布尔值
    auto toBoolean(std::string_view text_) -> std::tuple<size_t, bool>{
        auto error = [](){
            throw JsonParseError("Invalid boolean.");
        };
        if(text_.empty() == true)error();
        //true
        if(text_[0] == 't'){
            if(text_.length() < 4
            || text_[1] != 'r'
            || text_[2] != 'u'
            || text_[3] != 'e'
            || (text_.length() > 4 && false == (    //后面允许跟的符号
                   isSpace(text_[4]) == true
                || text_[4] == ','
                || text_[4] == ']'
                || text_[4] == '}'
                ))
            )   error();
            return {4 , true};
        }
        //false
        else if(text_[0] == 'f'){
            if(text_.length() < 5
            || text_[1] != 'a'
            || text_[2] != 'l'
            || text_[3] != 's'
            || text_[4] != 'e'
            || (text_.length() > 5 && false == (
                   isSpace(text_[5]) == true
                || text_[5] == ','
                || text_[5] == ']'
                || text_[5] == '}'
                ))
            )   error();
            return {5 , false};
        }
        else error();
        return {0, false};  //实际逻辑不会走到这里
    };
    
    //null  空
    auto toNull(std::string_view text_) -> std::tuple<size_t, NullNode>{
        auto error = [](){
            throw JsonParseError("Invalid null.");
        };
        if(text_.length() < 4)error();
        if(text_[0] != 'n'
        || text_[1] != 'u'
        || text_[2] != 'l'
        || text_[3] != 'l'
        || (text_.length() > 4 && false == (
               isSpace(text_[4]) == true
            || text_[4] == ','
            || text_[4] == ']'
            || text_[4] == '}'
            ))
        )   error();
        
        return {4, NullNode()};
    };
    
    //object json对象
    auto toObject(std::string_view text_) -> std::tuple<size_t, std::unordered_map<std::string, JsonNode>>{
        size_t len = 0;
        std::unordered_map<std::string, JsonNode> result;
        int step = 0;   //1key前 2key 3key后 4value 5value后
        std::string keyTemp;
        auto error = [](){
            throw JsonParseError("Invalid object.");
        };

        if(text_.length() < 2)error();
        if(text_[0] != '{')error();
        
        for(len = 1; len < text_.length(); ++len){
            const char c = text_[len];
            if(isSpace(c) == true)continue;
            switch(step){
                case 0:
                    if(c == '}')return {len + 1, result};      //空obj
                case 1: //key
                    if(c == '\"'){
                        size_t keyLen;
                        std::tie(keyLen, keyTemp) = toString(text_.substr(len));
                        len += keyLen - 1;
                        step = 2;
                    }
                    else error();
                    break;
                case 2: //after key
                    if(c == ':') step = 3;
                    else error();
                    break;
                case 3:{ //value
                    if(c == '\"'    //string
                    || c == '-' || (c >= '0' && c <= '9') //number
                    || c == 'f' || c == 't'     //boolean
                    || c == 'n'     //null
                    || c == '{'     //object
                    || c == '['     //array
                    ){
                        if(result.find(keyTemp) != result.end())error();//key判重复
                        auto [nodeLen, nodeValue] = toValue(text_.substr(len));
                        len += nodeLen - 1;
                        result[keyTemp] = JsonNode::fromValue(nodeValue);
                        keyTemp.clear();
                        step = 4;
                    }
                    else error();
                    break;
                }case 4: //after value
                    if(c == ',') step = 1;
                    else if(c == '}')return {len + 1, result};
                    else error();
                    break;
                default:
                    break;
            }
        }
        error();
        return {0, {}};
    };
        
    //array 数组
    auto toArray(std::string_view text_) -> std::tuple<size_t, std::vector<JsonNode>>{
        size_t len = 0;
        std::vector<JsonNode> result;
        int step = 0;   //1node 2before node
        auto error = [](){
            throw JsonParseError("Invalid array.");
        };
        
        if(text_.length() < 2)error();
        if(text_[0] != '[')error();
        for(len = 1; len < text_.length(); ++len){
            const char c = text_[len];
            if(isSpace(c) == true)continue;
            switch(step){
                case 0:
                    if( c == ']')return {len + 1, result};
                case 1: //解析node
                    if(c == '-' || (c >= '0' && c <= '9')   //number 
                    || c == '\"'    //string
                    || c == '{'     //object
                    || c == '['     //array
                    || c == 'f' || c == 't' //boolean
                    || c == 'n'     //null
                    ){

                        auto [nodeLen, nodeValue] = toValue(text_.substr(len));
                        len += nodeLen - 1;
                        result.emplace_back(JsonNode::fromValue(nodeValue));
                        step = 2;
                    }
                    else error();
                    break;
                case 2:     //等待逗号
                    if(c == ',')step = 1;
                    else if(c == ']')return {len + 1, result};
                    else error();
                    break;
            }
        }
        error();
        return {0, {}};    
    };

    //json节点初始化
    JsonNode::JsonNode(std::string_view node_){
        size_t len;
        std::tie(len, m_value) = toValue(node_);
        for(;len < node_.length(); ++len){
            const char c = node_[len];
            // 如果跟有非空垃圾信息
            if(isSpace(c) == false) throw JsonParseError("Invalid node.");
        }
    }
    auto JsonNode::fromValue(const ValueType& value_) -> JsonNode{
        JsonNode result;
        result.m_value = value_;
        return result;
    }

    //判断类型
    auto JsonNode::type(void) const -> NodeType{
        auto isNumber = std::get_if<double>(&m_value);
        if(isNumber)return NodeType::number;

        auto isString = std::get_if<std::string>(&m_value);
        if(isString)return NodeType::string;

        auto isObject = std::get_if<std::unordered_map<std::string, JsonNode>>(&m_value);
        if(isObject)return NodeType::object;

        auto isArray = std::get_if<std::vector<JsonNode>>(&m_value);
        if(isArray)return NodeType::array;
        
        auto isBoolean = std::get_if<bool>(&m_value);
        if(isBoolean)return NodeType::boolean;

        return NodeType::null;
    }

    //获取
    auto JsonNode::asObject(void) const -> const std::unordered_map<std::string, JsonNode>&{
        return std::get<std::unordered_map<std::string, JsonNode>>(m_value);
    } 
    auto JsonNode::asArray(void) const -> const std::vector<JsonNode>&{
        return std::get<std::vector<JsonNode>>(m_value);
    }
    auto JsonNode::asString(void) const ->  const std::string&{
        return std::get<std::string>(m_value);
    }
    auto JsonNode::asNumber(void) const -> double{
        return std::get<double>(m_value);
    }
    auto JsonNode::asBoolean(void) const -> bool{
        return std::get<bool>(m_value);
    }

    auto JsonNode::asObject(void) -> std::unordered_map<std::string, JsonNode>&{
        return std::get<std::unordered_map<std::string, JsonNode>>(m_value);
    } 
    auto JsonNode::asArray(void) -> std::vector<JsonNode>&{
        return std::get<std::vector<JsonNode>>(m_value);
    }
    auto JsonNode::asString(void) ->  std::string&{
        return std::get<std::string>(m_value);
    }
    //前向声明
    static auto jsonStringToStdString(const std::string& nodeStr_) -> std::string;
    static auto jsonNumberToStdString(double nodeNumber_) -> std::string;
    static auto jsonBooleanToStdString(bool nodeBoolean_) -> std::string;
    static auto jsonNullToStdString(NullNode nodeNull_) -> std::string;
    static auto jsonArrayToStdString(const std::vector<JsonNode> nodeArray_, size_t depth_) -> std::string;
    static auto jsonObjectToStdString(const std::unordered_map<std::string, JsonNode>& nodeObj_, size_t depth_)-> std::string;

    //获取带缩进的空字符串
    static auto getSpaceString(size_t depth_) -> std::string{
        std::string result;
        for(size_t i = 0; i < depth_; ++i){
            result += "    ";
        }
        return result;
    }

    static auto jsonValueToStdString(const JsonNode::ValueType& jsonValue_, size_t depth_) -> std::string{
        if(auto p = std::get_if<std::vector<JsonNode>>(&jsonValue_))return jsonArrayToStdString(*p, depth_);
        else if(auto p = std::get_if<std::unordered_map<std::string, JsonNode>>(&jsonValue_))return jsonObjectToStdString(*p, depth_);
        else if(auto p = std::get_if<double>(&jsonValue_))return jsonNumberToStdString(*p);
        else if(auto p = std::get_if<std::string>(&jsonValue_))return jsonStringToStdString(*p);
        else if(auto p = std::get_if<bool>(&jsonValue_))return jsonBooleanToStdString(*p);
        else if(auto p = std::get_if<NullNode>(&jsonValue_))return jsonNullToStdString(*p);
        throw JsonWriteError("Invalid value.");
    }
    
    //字符串序列化
    auto jsonStringToStdString(const std::string& nodeStr_) -> std::string{
        std::string result;
        result += "\"";
        for(const char c : nodeStr_){
            switch(c){
                case '\"':  //  "
                    result += "\\\"";
                    break;
                case '\\':  //  '\'
                    result += "\\\\";
                    break;
                case '\b':   //  \b退格
                    result += "\\b";
                    break;
                case '\f':   //  \f 换页
                    result += "\\f";
                    break;
                case '\n':   //  \n换行
                    result += "\\n";
                    break;
                case '\r':   //  \r回车
                    result += "\\r";
                    break;
                case '\t':   //  \t tab
                    result += "\\t";
                    break;
                default:
                    result += c;
                    break;
            }    
        }
        result += "\"";
        return result;
    }
   
    //number 序列化
    static auto jsonNumberToStdString(double nodeNumber_) -> std::string{
        if(!std::isfinite(nodeNumber_)){
            throw JsonWriteError("NaN or Infinity cannot be serialized as JSON number.");
        }

        // double 最短表示最长 24 字符（-1.7976931348623157e+308），32 足够
        char buffer[32];
        auto [end, ec] = std::to_chars(buffer, buffer + sizeof(buffer), nodeNumber_);
        if(ec != std::errc{}){
            throw JsonWriteError("Failed to convert number to string.");
        }
        return std::string(buffer, end);
    }
   
    //布尔 序列化
    static auto jsonBooleanToStdString(bool nodeBoolean_) -> std::string{
        std::string result;
        if(nodeBoolean_ == true)result += "true";
        else result += "false";
        return result;
    }

    //null 序列化
    static auto jsonNullToStdString(NullNode nodeNull_) -> std::string{
        (void) nodeNull_;

        std::string result;
        result += "null";
        return result;
    }
    
    // 数组 序列化
    static auto jsonArrayToStdString(const std::vector<JsonNode> nodeArray_, size_t depth_) -> std::string{
        std::string result;
        if(nodeArray_.empty()){
            result += "[]";
            return result;
        }
        result += "[\n"; 
        for(size_t i = 0 ; i < nodeArray_.size(); ++i){
            const JsonNode& node = nodeArray_[i];
            result += getSpaceString(depth_ + 1);
            result += node.parseToString(depth_ + 1);
            if(i < nodeArray_.size() - 1)result += ",";
            result += "\n";
        }
        result += getSpaceString(depth_) + "]";
        return result;
    }
    
    //对象 序列化
    static auto jsonObjectToStdString(const std::unordered_map<std::string, JsonNode>& nodeObj_, size_t depth_)-> std::string{
        std::string result;
        if(nodeObj_.empty() == true){
            result += "{}";
            return result;
        }
        result += "{\n";
        for(auto p = nodeObj_.begin(); p != nodeObj_.end(); ++p){

            result += getSpaceString(depth_ + 1) + jsonStringToStdString(p->first);
            result += ": " + p->second.parseToString(depth_ + 1);
            if(std::next(p) != nodeObj_.end())result += ",";
            result += "\n";
        }
        result += getSpaceString(depth_) + "}";
        return result;
    }


    //序列化
    auto JsonNode::parseToString(size_t depth_) const -> std::string{
        return jsonValueToStdString(m_value, depth_);
    }

}
