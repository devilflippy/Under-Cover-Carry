// Runtime data belongs next to the ASI, under a directory named after it.
// Keep the original module filename for host detection. No current-directory dependency.
#pragma once
#include <windows.h>
#include <string>

namespace modfiles {
inline bool exists(const std::wstring& path) {
    const auto flags = GetFileAttributesW(path.c_str());
    return flags != INVALID_FILE_ATTRIBUTES && !(flags & FILE_ATTRIBUTE_DIRECTORY);
}
inline std::wstring prefer(const std::wstring& current, const std::wstring& legacy) {
    return exists(current) || !exists(legacy) ? current : legacy;
}
// A manager update may replace shipped files. Seed personal files only once,
// never overwrite, never remove an old file. Fall back on read-only installs.
inline std::wstring seed(const std::wstring& current, const std::wstring& legacy,
                         const std::wstring& defaults = {}) {
    if (exists(current)) return current;
    const auto& source = exists(legacy) ? legacy : defaults;
    if (source.empty() || !exists(source)) return current;
    if (CopyFileW(source.c_str(),current.c_str(),TRUE) || exists(current)) return current;
    return source;
}
struct Files {
    std::wstring oldBase, root, base;
    void init(const std::wstring& module) {
        const auto sep=module.find_last_of(L"\\/");
        oldBase=module.substr(0,module.find_last_of(L'.'));
        root=oldBase+L"\\";
        base=root+oldBase.substr(sep==std::wstring::npos?0:sep+1);
        if (GetFileAttributesW(oldBase.c_str())==INVALID_FILE_ATTRIBUTES)
            CreateDirectoryW(oldBase.c_str(),nullptr);
    }
    std::wstring config() const {
        return seed(base+L".ini",oldBase+L".ini",base+L".default.ini");
    }
    std::wstring model() const { return base+L".default.ini"; } // the template
    std::wstring presets() const {
        return seed(base+L".memoire.txt",oldBase+L".memoire.txt");
    }
    std::wstring table() const {
        return prefer(root+L"Data\\"+base.substr(root.size())+L".txt",oldBase+L".txt");
    }
    std::wstring language(const std::string& code) const {
        const std::wstring suffix=L"."+std::wstring(code.begin(),code.end())+L".txt";
        return prefer(root+L"Languages\\"+base.substr(root.size())+suffix,oldBase+suffix);
    }
};
inline std::wstring icon(const std::wstring& folder,const std::wstring& relative) {
    return prefer(folder+L"\\Icons"+relative,folder+relative);
}
} // namespace modfiles
