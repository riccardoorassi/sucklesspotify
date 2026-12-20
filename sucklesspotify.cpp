#include <iostream>
#include <string>
#include <vector>


#ifdef _WIN32
#include <windows.h>
void enableColors() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;
    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) return;
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}
#else
void enableColors() {}
#endif



void list_songs(){

}

void search(){

}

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
    return 0;
}