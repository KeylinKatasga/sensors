#ifndef SENSORS_PARAMLOADER
#define SENSORS_PARAMLOADER

#include <filesystem>
#include <toml.hpp>

class ParamLoader {
public:
    static ParamLoader& GetInstance(
        const std::filesystem::path& path) {
        static ParamLoader instance(path);
        return instance;
    }

    ParamLoader(const ParamLoader&) = delete;
    ParamLoader& operator=(const ParamLoader&) = delete;

    template<class T, class... Keys>
    T GetParam(const Keys &...keys) const {
        return toml::find<T>(data_, keys...);
    }

private:
    explicit ParamLoader(const std::filesystem::path& path)
        : data_(toml::parse(path.string())) {}

    toml::value data_;
};

#endif
