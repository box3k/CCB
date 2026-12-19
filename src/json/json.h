#ifndef JSON_H
#define JSON_H
#include <string>
#include <string_view>
#include <vector>
#include <unordered_map>
#include <variant>
#include <stdexcept>

namespace js {

    //json解析时异常
    class JsonParseError: public std::runtime_error{
    public:
        explicit JsonParseError(const std::string& msg)
            : std::runtime_error(msg){}
    };

    //json序列化时异常
    class JsonWriteError: public std::runtime_error{
    public:
        explicit JsonWriteError(const std::string& msg)
            : std::runtime_error(msg){}
    };

    //节点类型枚举
    enum class NodeType{
        object,
        array,
        string,
        number,
        boolean,
        null
    };
    
    //空节点
    class NullNode{};

    //节点类
    class JsonNode{
    public:
        //值别名
        using ValueType = std::variant<
            NullNode,
            std::unordered_map<std::string, JsonNode>,      //object
            std::vector<JsonNode>,                           //array
            std::string,    //string
            double,         //number
            bool            //boolean
            >;
    private:    
        ValueType m_value;

    public:
        JsonNode() = default;
        JsonNode(std::string_view node_);
        static auto fromValue(const ValueType& value_) -> JsonNode;
        auto type(void) const -> NodeType;                                              //节点类型
        auto asNumber(void) const -> double;                                           //作为数字读取
        auto asBoolean(void) const -> bool;                                          //作为布尔值读取
        auto asString(void) const ->  const std::string&;                              //作为字符串读取
        auto asArray(void) const -> const std::vector<JsonNode>&;                      //作为数组读取
        auto asObject(void) const -> const std::unordered_map<std::string, JsonNode>&; //作为JSON对象读取
        auto asString(void) -> std::string&;                              //作为字符串读取
        auto asArray(void) -> std::vector<JsonNode>&;                      //作为数组读取
        auto asObject(void) -> std::unordered_map<std::string, JsonNode>&; //作为JSON对象读取
        
        // 序列化为文本
        auto parseToString(size_t depth_ = 0) const -> std::string;

    };

}
#endif // JSON_H
