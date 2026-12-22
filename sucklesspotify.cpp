#include <iostream>
#include <string>
#include <vector>
#include <curl/curl.h>
#include <nlohmann/json.hpp>
using std::vector; using std::cin; using std::cout; using std::string;

#ifdef _WIN32
#include <windows.h>
void enableColors() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;
    DWORD dwMode{};
    if (!GetConsoleMode(hOut, &dwMode)) return;
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}
#else
void enableColors() {}
#endif

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* s) {
    s->append(static_cast<char*>(contents), size * nmemb);
    return size * nmemb;
}

void list_songs(){

}

void search(){

}

vector<string> Playlists = {};


int main(){
    enableColors();

    const char* spotifyGreen = "\033[38;2;29;185;84m";
    const char* reset        = "\033[0m";
    const char* banner = R"(
                 _    _                                 _   _  __       
  ___ _   _  ___| | _| | ___  ___ ___   ___ _ __   ___ | |_(_)/ _|_   _ 
 / __| | | |/ __| |/ / |/ _ \/ __/ __| / __| '_ \ / _ \| __| | |_| | | |
 \__ \ |_| | (__|   <| |  __/\__ \__ \ \__ \ |_) | (_) | |_| |  _| |_| |
 |___/\__,_|\___|_|\_\_|\___||___/___/ |___/ .__/ \___/ \__|_|_|  \__, |
                                           |_|                    |___/ 
    )";
    std::cout << spotifyGreen << banner << reset << '\n';
    CURL* curl = curl_easy_init();
    std::string response;

    if (curl) {
        struct curl_slist* headers = nullptr;
        headers = curl_slist_append(headers, "Content-Type: application/x-www-form-urlencoded");
        // Replace with Base64 encoding of "YOUR_CLIENT_ID:YOUR_CLIENT_SECRET"
        headers = curl_slist_append(headers, "Authorization: Basic YOUR_BASE64_CREDENTIALS");

        curl_easy_setopt(curl, CURLOPT_URL, "https://accounts.spotify.com/api/token");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, "grant_type=client_credentials");
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

        CURLcode res = curl_easy_perform(curl);
        if (res == CURLE_OK) {
            auto j = nlohmann::json::parse(response);
            std::string token = j["access_token"];
            std::cout << "Token: " << token << std::endl;
        }
        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
    }
    return 0;
}
