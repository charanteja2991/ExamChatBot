#pragma once

#include <nlohmann/json.hpp>
#include <string>

constexpr const char *kModel = "gemini-3.5-flash-lite";

size_t WriteCallback(void *, size_t, size_t, void *);

std::string BuildSystemInstruction();
bool CallGemini(const std::string &, const nlohmann::json &, const nlohmann::json &, std::string &,
                std::string &);
