#ifndef ARG_H
#define ARG_H

#include <memory>
#include <string>
#include <vector>

class Arg{
private:
    std::vector<std::string> m_argv;    //转存完整输入
    std::vector<std::string> m_options; //选项
    std::vector<std::string> m_params;  //参数
    std::string m_appName;              //应用名称
    std::unique_ptr<Arg> m_forward = nullptr; // -- 之后的视为转发

    enum class argType{
        shrotOption,
        longOption,
        param,
        forward,
        none
    };

    argType argTypeOf(const std::string& arg);
    void init(const std::vector<std::string>& argv_);

public:
    //不包括名称信息
    Arg(const std::string appName_, const std::vector<std::string>& argv_);

    //处理原始输入
    Arg(int argc_, char** argv_);

    const std::string& appName() const;
    const std::vector<std::string>& argv() const;       //原始输入
    bool hasForward() const;                            //是否有转发
    const Arg& forward() const;                         //获取转发的引用
    const std::vector<std::string>& params() const;     //参数
    const std::vector<std::string>& options() const;    //选项
    bool hasParam(const std::string& param_) const;
    bool hasOption(const std::string& option_) const;
};


#endif // ARG_H
