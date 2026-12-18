#include <curl/curl.h>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>

#include "functions.hpp"
#include "logger.hpp"

using json = nlohmann::json;

int main()
{
    loginfo << "======================== NEW START ========================";
    //    const char *env_key = std::getenv("");
    std::string api_key = "";
    if (api_key.empty())
    {
        std::cout << "Enter your Gemini API Key: ";
        std::getline(std::cin, api_key);
        if (api_key.empty())
        {
            std::cerr << "API key cannot be empty. Exiting.\n";
            logwarn << "API key is incomplete";
            return 1;
        }
    }

    if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK)
    {
        std::cerr << "Failed to initialize global cURL state.\n";
        logerr << "Failed to initialize global cURL state. Stopping the program";
        return 1;
    }

    const json system_instruction = {{"parts", {{{"text", BuildSystemInstruction()}}}}};
    json contents_history = json::array();

    std::cout << "=== C++ CLI Examiner Chatbot ===\n"
              << "Ask for questions on a topic, submit answers to get graded, or ask for hints.\n"
              << "Type 'exit' or 'quit' to end the session.\n\n";

    std::string user_input;
    while (true)
    {
        std::cout << "You: ";
        if (!std::getline(std::cin, user_input))
        {
            break;
        }

        if (user_input == "exit" || user_input == "quit")
        {
            std::cout << "Session ended. Good luck!\n";
            loginfo << "User Quits";
            break;
        }

        if (user_input.empty())
        {
            continue;
        }

        json user_turn = {{"role", "user"}, {"parts", {{{"text", user_input}}}}};
        contents_history.push_back(user_turn);

        std::string assistant_reply;
        std::string error_msg;

        if (!CallGemini(api_key, system_instruction, contents_history, assistant_reply, error_msg))
        {
            // Remove the failed turn so history stays consistent
            contents_history.erase(contents_history.size() - 1);
            std::cerr << "\n[Error] " << error_msg << "\n\n";
            logerr << error_msg;
            continue;
        }

        json model_turn = {{"role", "model"}, {"parts", {{{"text", assistant_reply}}}}};
        contents_history.push_back(model_turn);

        std::cout << "\nExaminer:\n";

        [&assistant_reply]()
        {
            for (const char &c : assistant_reply)
            {
                if (c == '*' &&
                    (*(&c + 1) == 'A' || *(&c + 1) == 'B' || *(&c + 1) == 'C' || *(&c + 1) == 'D'))
                    continue;
                std::cout << c;
            }
        }();
        std::cout << "\n\n";
    }

    loginfo << "======================== THE END ========================";
    curl_global_cleanup();
    return 0;
}
