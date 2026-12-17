#pragma once

#include <httplib.h>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>
#include <vector>

inline std::vector<float> get_embedding(
    const std::string& text,
    const std::string& model = "nomic-embed-text"
) {
    httplib::Client cli("127.0.0.1", 11434);
    cli.set_read_timeout(30);

    nlohmann::json payload = {
        {"model", model},
        {"prompt", text}
    };

    auto res = cli.Post("/api/embeddings", payload.dump(), "application/json");
    if (!res) {
        throw std::runtime_error("get_embedding: could not reach Ollama at 127.0.0.1:11434");
    }
    if (res->status != 200) {
        throw std::runtime_error("get_embedding: HTTP " + std::to_string(res->status) + " - " + res->body);
    }

    auto j = nlohmann::json::parse(res->body);
    return j.at("embedding").get<std::vector<float>>();
}

inline std::string generate(
    const std::string& prompt,
    const std::string& model = "llama3.2:1b"
) {
    httplib::Client cli("127.0.0.1", 11434);
    cli.set_read_timeout(120);

    nlohmann::json payload = {
        {"model", model},
        {"prompt", prompt},
        {"stream", false}
    };

    auto res = cli.Post("/api/generate", payload.dump(), "application/json");
    if (!res) {
        throw std::runtime_error("generate: could not reach Ollama at 127.0.0.1:11434");
    }
    if (res->status != 200) {
        throw std::runtime_error("generate: HTTP " + std::to_string(res->status) + " - " + res->body);
    }

    auto j = nlohmann::json::parse(res->body);
    return j.at("response").get<std::string>();
}
