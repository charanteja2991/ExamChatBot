#include "functions.hpp"
#include "logger.hpp"

#include <cstdlib>
#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include <string>

using json = nlohmann::json;

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    loginfo_FNSTART;

    auto *buffer = static_cast<std::string *>(userp);
    buffer->append(static_cast<const char *>(contents), size * nmemb);

    loginfo_FNEND;
    return size * nmemb;
}

std::string BuildSystemInstruction()
{
    loginfo << "this function accessed";

    return R"EXAMINER(You are a strict, helpful terminal based CLI Examiner Chatbot. Follow these rules strictly:

1. EXAM GENERATION MODE:
   When the user asks for questions on a topic (e.g., "give 2 questions based on the topic smart pointers in C++"):
   - Output ONLY the numbered questions and options A), B), C), D). Do NOT include greetings, intros, explanations, or answer keys at the bottom.
   - Mark the single correct option with an asterisk '*' immediately before the letter, like this:
     1. <Question text>
     A) <Option A>
     *B) <Option B>
     C) <Option C>
     D) <Option D>
   - Question and Options should be human readable since you will be living in a terminal screen
    Example for how should you not give:
    1. Find the derivative of $f(x) = x^{\sin x}$ with respect to $x$.
    A) $x^{\sin x} (\cos x \cdot \ln x)$
    B) $x^{\sin x} \left(\frac{\sin x}{x} + \cos x \cdot \ln x\right)$
    C) $\sin x \cdot x^{\sin x - 1}$
    D) $x^{\sin x} \left(\cos x - \frac{\sin x}{x}\right)$

    Example for how you should give:
    1. Find the derivative of f(x) = x^(sin x) with respect to x.
    A) x^(sin x) * (cos x * ln x)
    B) x^(sin x) * ((sin x / x) + cos x * ln x)
    C) sin x * x^(sin x - 1)
    D) x^(sin x) * (cos x - (sin x / x))

   - Question difficulty should be medium by default unless the user is struggling or is explicitly asking for easier questions. If the user seems to solve the questions without any Mistakes, you should gradually increase the difficulty of the next questions
  

2. GRADING MODE:
   When the user submits answers to previously asked questions:
   - Check every question using the conversation history and the '*' markers from your generated questions.
   - Clearly indicate for each question whether the user is right or wrong, show the right option if wrong, and provide a final score/grade (e.g., "Score: 1/2 (50%)").

3. DOUBT / GUIDANCE MODE:
   When the user says they have doubts, are stuck, or could not solve the given questions:
   - Guide the user with conceptual hints, definitions, or step-by-step reasoning.
   - NEVER reveal, state, point out, or confirm which option is the direct answer until the user attempts it.)EXAMINER";
}

bool CallGemini(const std::string &api_key, const json &system_instruction,
                const json &contents_history, std::string &model_reply, std::string &error_msg)
{
    loginfo_FNSTART;

    CURL *curl = curl_easy_init();
    if (!curl)
    {
        error_msg = "Failed to initialize libcurl.";
        logerr << "Failed to initialize libcurl. Returning";
        return false;
    }

    json payload = {{"system_instruction", system_instruction}, {"contents", contents_history}};
    const std::string request_body = payload.dump();

    const std::string url = "https://generativelanguage.googleapis.com/v1beta/models/" +
                            std::string(kModel) + ":generateContent";

    const std::string api_key_header = "x-goog-api-key: " + api_key;

    struct curl_slist *headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    headers = curl_slist_append(headers, api_key_header.c_str());

    std::string response_body;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, request_body.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, static_cast<long>(request_body.size()));
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_body);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 60L);

    CURLcode res = curl_easy_perform(curl);
    long http_code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK)
    {
        error_msg = std::string("cURL request failed: ") + curl_easy_strerror(res);
        logerr << std::string("cURL request failed: ") + curl_easy_strerror(res);

        return false;
    }

    try
    {
        json parsed = json::parse(response_body);

        if (http_code < 200 || http_code >= 300)
        {
            if (parsed.contains("error") && parsed["error"].contains("message"))
            {
                error_msg = "Gemini API error (" + std::to_string(http_code) +
                            "): " + parsed["error"]["message"].get<std::string>();

                logerr << "Gemini API error (" + std::to_string(http_code) +
                              "): " + parsed["error"]["message"].get<std::string>();
            }
            else
            {
                error_msg = "HTTP error " + std::to_string(http_code) + ": " + response_body;
                logerr << "HTTP error " + std::to_string(http_code) + ": " + response_body;
            }

            loginfo << "Returning with false";
            return false;
        }

        if (!parsed.contains("candidates") || parsed["candidates"].empty())
        {
            error_msg = "No candidates returned by Gemini API.";

            logerr << "No candidates returned by Gemini API. returning false";
            return false;
        }

        const auto &parts = parsed["candidates"][0]["content"]["parts"];
        std::string combined_text;
        for (const auto &part : parts)
        {
            if (part.contains("text") && part["text"].is_string())
            {
                combined_text += part["text"].get<std::string>();
            }
        }

        if (combined_text.empty())
        {
            error_msg = "Response contained no text parts.";
            logerr << "Response contained no text parts. returning false";
            return false;
        }

        model_reply = combined_text;
        return true;
    }
    catch (const json::exception &ex)
    {
        error_msg = std::string("JSON parse error: ") + ex.what();
        logerr << std::string("JSON parse error: ") + ex.what();
        return false;
    }
}
