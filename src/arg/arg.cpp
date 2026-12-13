#include "arg.h"

#include <utility>

Arg::argType Arg::argTypeOf(const std::string& arg){
    if(arg == "-" || arg == "")
        return argType::none;
    if(arg == "--")
        return argType::forward;
    if(arg[0] == '-'){
        if(arg[1] == '-')return argType::longOption;
        else return argType::shrotOption;
    }
    else return argType::param;
}

void Arg::init(const std::vector<std::string>& argv_){
    //逐字节扫描原始输入
    for(int i = 0; i < static_cast<int>(argv_.size()); ++i){
        std::string arg = argv_[i];
        switch (argTypeOf(arg)) {
            case argType::shrotOption:
                arg.erase(0, 1);
                for (char c : arg){
                    m_options.emplace_back(1, c);
                }
                break;
            case argType::longOption:
                arg.erase(0, 2);
                m_options.emplace_back(arg);
                break;
            case argType::param:
                m_params.emplace_back(arg);
                break;
            case argType::forward:{
                std::vector<std::string> forwardArgv(argv_.begin() + i + 1, argv_.end());
                m_forward = std::make_unique<Arg>(m_appName, forwardArgv);
                return;
            }
            case argType::none:
                break;
        }
    }
}

Arg::Arg(const std::string appName_, const std::vector<std::string>& argv_)
    : m_argv(argv_), m_appName(std::move(appName_)){
    init(m_argv);
}

Arg::Arg(int argc_, char** argv_){
    m_appName = argv_[0];
    for(int i = 1; i < argc_; ++i){
        m_argv.emplace_back(argv_[i]);
    }
    init(m_argv);
}

const std::string& Arg::appName() const{
    return m_appName;
}

const std::vector<std::string>& Arg::argv() const{
    return m_argv;
}

bool Arg::hasForward() const{
    return m_forward != nullptr;
}

const Arg& Arg::forward() const{
    return *m_forward;
}

const std::vector<std::string>& Arg::params() const{
    return m_params;
}

const std::vector<std::string>& Arg::options() const{
    return m_options;
}

bool Arg::hasParam(const std::string& param_) const{
    for(const auto& p : m_params){
        if(param_ == p)return true;
    }
    return false;
}

bool Arg::hasOption(const std::string& option_) const{
    for(const auto& p : m_options){
        if(option_ == p)return true;
    }
    return false;
}

