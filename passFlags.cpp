#include "passFlags.hpp"

#include <cstdint>
#include <limits>
#include <string>

bool fromJSON( // Required name for LLVM struct matching. (apparently)
    const llvm::json::Value &E,
    restructureLimitsArgs &Out,
    llvm::json::Path path
) {
    llvm::json::ObjectMapper O(E, path);
    if (!O) return false;

    int64_t depth = Out.depth;
    if (
        !O.mapOptional("enable", Out.enable) ||
        !O.mapOptional("ignoreOrder", Out.ignoreOrder) ||
        !O.mapOptional("depth", depth)
    ) {return false;}

    if (depth < -1 || depth > std::numeric_limits<int8_t>::max()) {
        path.field("depth").report("depth must be between -1 and 127");
        return false;
    }

    Out.depth = static_cast<int8_t>(depth);
    return true;
}

bool fromJSON(
    const llvm::json::Value &E,
    compilationArguments &Out,
    llvm::json::Path path
) {
    llvm::json::ObjectMapper O(E, path);
    return O &&
    O.mapOptional("codeFileName", Out.codeFileName) &&
    O.mapOptional("ignorePrecision", Out.ignorePrecision) &&
    O.mapOptional("restructureLimits", Out.restructLimits);
}

// Parses with LLVM's json thing.
llvm::Expected<compilationArguments> parseConfigFile(std::string filepath) {
    auto File = llvm::MemoryBuffer::getFile(filepath);
    if (std::error_code e = File.getError()) {
        return llvm::createStringError(e, "Failed to open config file");
    }

    return llvm::json::parse<compilationArguments>(
        File.get()->getBuffer(), filepath.c_str());
}