
#ifndef MPVCLIENT_HPP
#define MPVCLIENT_HPP

#include <iostream>
#include <string>
#include <cstring>
#include <cerrno>
#include <cstddef>
#include <sys/types.h>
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
        if (socket_path.size() >= sizeof(sockaddr_un::sun_path)) {
            std::cerr << "Ścieżka socketu mpv jest za długa: " << socket_path << '\n';
            return false;
        }

        int sock = socket(AF_UNIX, SOCK_STREAM, 0);
        if (sock < 0) {
            std::cerr << "Błąd tworzenia gniazda mpv: " << std::strerror(errno) << '\n';
            return false;
        }

        struct sockaddr_un addr;
        std::memset(&addr, 0, sizeof(addr));
        addr.sun_family = AF_UNIX;
        std::memcpy(addr.sun_path, socket_path.c_str(), socket_path.size() + 1);

        const auto address_length = static_cast<socklen_t>(
            offsetof(sockaddr_un, sun_path) + socket_path.size() + 1);
        if (connect(sock, reinterpret_cast<struct sockaddr*>(&addr), address_length) < 0) {
            const int error = errno;
            std::cerr << "Nie można połączyć z mpv (" << socket_path << "): "
                      << std::strerror(error) << '\n';
            close(sock);
            return false;
        }

        // Ważne: mpv wymaga znaku nowej linii (\n) na końcu każdej komendy JSON
        std::string payload = json_command + "\n";
        std::size_t sent = 0;
        while (sent < payload.length()) {
            const ssize_t result = send(sock, payload.data() + sent, payload.length() - sent,
                                        MSG_NOSIGNAL);
            if (result < 0) {
                if (errno == EINTR) continue;
                const int error = errno;
                std::cerr << "Błąd wysyłania komendy do mpv (" << socket_path << "): "
                          << std::strerror(error) << '\n';
                close(sock);
                return false;
            }
            if (result == 0) {
                std::cerr << "Połączenie z mpv zostało zamknięte podczas wysyłania komendy ("
                          << socket_path << ")\n";
                close(sock);
                return false;
            }
            sent += static_cast<std::size_t>(result);
        }

        close(sock);
        return true;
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