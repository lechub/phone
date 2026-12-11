
#ifndef MPVCLIENT_HPP
#define MPVCLIENT_HPP

#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>


class MpvClient {
private:
    std::string socket_path;

public:
    MpvClient(const std::string& path = "/tmp/mpvsocket") : socket_path(path) {}

    // Wysyła pojedynczą komendę JSON do gniazda mpv
    bool sendCommand(const std::string& json_command) {
        int sock = socket(AF_UNIX, SOCK_STREAM, 0);
        if (sock < 0) {
            std::cerr << "Błąd tworzenia gniazda\n";
            return false;
        }

        struct sockaddr_un addr;
        std::memset(&addr, 0, sizeof(addr));
        addr.sun_family = AF_UNIX;
        std::strncpy(addr.sun_path, socket_path.c_str(), sizeof(addr.sun_path) - 1);

        if (connect(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
            std::cerr << "Nie można połączyć z mpv (" << socket_path << ")\n";
            close(sock);
            return false;
        }

        // Ważne: mpv wymaga znaku nowej linii (\n) na końcu każdej komendy JSON
        std::string payload = json_command + "\n";
        ssize_t sent = write(sock, payload.c_str(), payload.length());
        
        close(sock);
        return sent == static_cast<ssize_t>(payload.length());
    }

    // Metody pomocnicze
    bool play(const std::string& file_path) {
        std::string cmd = R"({ "command": ["loadfile", ")" + file_path + R"(", "replace"] })";
        return sendCommand(cmd);
    }

    bool stop() {
        return sendCommand(R"({ "command": ["stop"] })");
    }

    bool setVolume(int volume) {
        std::string cmd = R"({ "command": ["set_property", "volume", )" + std::to_string(volume) + R"(] })";
        return sendCommand(cmd);
    }
};

// int main() {
//     MpvClient mpv("/tmp/mpvsocket");

//     std::cout << "Odtwarzanie...\n";
//     mpv.play("/sciezka/do/twojego/pliku.ogg");

//     sleep(3); // Odtwarza przez 3 sekundy

//     std::cout << "Zatrzymywanie...\n";
//     mpv.stop();

//     return 0;
// }

#endif // MPVCLIENT_HPP