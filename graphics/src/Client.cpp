
#include "Client.hpp"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/poll.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "ByteArray.hpp"
#include "CustomError.hpp"
#include "Handlers.hpp"
#include "Logger.hpp"

Cclient::Cclient(std::string address, int port) {
    this->_sock_fd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (this->_sock_fd_ == -1) {
        throw std::exception();
    }
    if (setsockopt(this->_sock_fd_, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT,
                   &ENABLE, sizeof(int)) < 0) {
        throw std::exception();
    }

    this->_socket_.sin_port = htons(port);
    this->_socket_.sin_family = AF_INET;
    this->_socket_.sin_addr.s_addr = inet_addr(address.c_str());

    if (connect(this->_sock_fd_, (struct sockaddr *)&this->_socket_,
                sizeof(this->_socket_))) {
        throw SocketException("Couldn't connect to server: " +
                              std::string(strerror(errno)));
    }
    this->_servpoll_.fd = this->_sock_fd_;
    this->_servpoll_.events = POLLIN | POLLOUT | POLLERR | POLLHUP;
}

Cclient::~Cclient() {
    close(this->_sock_fd_);
}

std::optional<std::vector<Response>> Cclient::processBroacasts() {
    std::vector<Response> responses;
    while (_readBuffer_.find("\n") != std::string::npos) {
        Response r;
        if (_readBuffer_.find(" ") != std::string::npos) {
            r = {
                _readBuffer_.substr(0, _readBuffer_.find(' ')),
                _readBuffer_.substr(
                    _readBuffer_.find(' ') + 1,
                    _readBuffer_.find('\n') - _readBuffer_.find(' ') - 1),
            };
        } else {
            r = {_readBuffer_.substr(0, _readBuffer_.find('\n'))};
        }
        if (_readBuffer_.size() != 0) {
            _readBuffer_.erase(0, _readBuffer_.find('\n') + 1);
        }
        responses.push_back(r);
    }
    if (responses.size()) {
        return responses;
    }
    return std::nullopt;
}

void Cclient::catchBroadcasts() {
    int r = poll(&this->_servpoll_, 1, 0);

    if (r == -1) {
        throw ServException("Poll error");
    }
    if (this->_servpoll_.revents & POLLERR ||
        this->_servpoll_.revents & POLLHUP) {
        throw ServException("Server closed");
    }
    if (r == 0) {
        return;
    }
    if (this->_servpoll_.revents & POLLIN) {
        char response[30] = {0};
        int readed = read(this->_sock_fd_, &response, 29);

        if (readed == -1) {
            Logger::log(Logger::LogLevel::ERR, "Read Failed");
            return;
        }
        std::string res(response);
        _readBuffer_ += res;
    }
}

void Cclient::queryServ(Query &query) {
    ByteArray msg = query.code;
    if (query.query.getSize() != 0) {
        msg += " ";
        msg += query.query;
    }
    msg += "\n";
    while (msg.writeToFd(this->_sock_fd_)) {
    }
}

Client::Client(ClientArgs args) {
    this->args = args;
    this->_client_ = std::make_unique<Cclient>(args.address, args.port);
}

void Client::doQueries(GameInfo &state) {
    Query q;
    bool isquery = state.queries.tryPop(q);

    if (!isquery) {
        return;
    }
    this->_client_->queryServ(q);
}

void Client::doBroadcasts(GameInfo &state) {
    this->_client_->catchBroadcasts();
    std::optional<std::vector<Response>> resp =
        this->_client_->processBroacasts();

    if (resp.has_value()) {
        for (auto res : resp.value()) {
            if (Handlers::MAP.find(res.code) != Handlers::MAP.end()) {
                Handlers::MAP.at(res.code)(state, res);

                if (state.getLockers().find(res.code) !=
                    state.getLockers().end()) {
                    if (state.getLockers().at(res.code).first <= 1) {
                        state.getLockers().at(res.code).first -= 1;
                        state.getLockers().at(res.code).second(state);
                        state.getLockers().erase(res.code);
                    } else {
                        state.getLockers().at(res.code).first -= 1;
                    }
                }
            }
        }
    }
}
