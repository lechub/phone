#ifndef MPVCLIENT_HPP
#define MPVCLIENT_HPP

#include <iostream>
#include <string>
#include <clocale>

#include <mpv/client.h>

class MpvClient {
private:
    mpv_handle* handle = nullptr;

    bool ensureInitialized() {
        if (handle) return true;

        if (!std::setlocale(LC_NUMERIC, "C")) {
            std::cerr << "Nie można ustawić LC_NUMERIC na C przed inicjalizacją libmpv\n";
            return false;
        }

        handle = mpv_create();
        if (!handle) {
            std::cerr << "Nie można utworzyć instancji libmpv\n";
            return false;
        }

        const int status = mpv_initialize(handle);
        if (status < 0) {
            std::cerr << "Nie można zainicjalizować libmpv: "
                      << mpv_error_string(status) << '\n';
            mpv_terminate_destroy(handle);
            handle = nullptr;
            return false;
        }

        return true;
    }

    bool executeCommand(const char* args[]) {
        if (!ensureInitialized()) return false;

        const int status = mpv_command(handle, args);
        if (status < 0) {
            std::cerr << "Błąd komendy libmpv: " << mpv_error_string(status) << '\n';
            return false;
        }
        return true;
    }

public:
    MpvClient() = default;
    MpvClient(const MpvClient&) = delete;
    MpvClient& operator=(const MpvClient&) = delete;

    ~MpvClient() {
        if (handle) mpv_terminate_destroy(handle);
    }

    bool play(const std::string& file_path) {
        const char* args[] = {"loadfile", file_path.c_str(), "replace", nullptr};
        return executeCommand(args);
    }

    bool stop() {
        const char* args[] = {"stop", nullptr};
        return executeCommand(args);
    }

    bool setVolume(int volume) {
        const std::string value = std::to_string(volume);
        const char* args[] = {"set_property", "volume", value.c_str(), nullptr};
        return executeCommand(args);
    }
};

#endif // MPVCLIENT_HPP
