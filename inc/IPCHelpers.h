#ifndef _IPC_HELPERS_H_
#define _IPC_HELPERS_H_

#include <zmq.hpp>
#include <string>
#include <iostream>
#include <chrono>
#include <cstdint>
#include <vector>
#include <utility>
#include <initializer_list>
#include <tuple>
#include <sstream>
#include <iomanip>

#include <nlohmann/json.hpp>

#define kTCPDispAddrSend "tcp://127.0.0.1:22222"
#define kTCPAddrRecv "tcp://127.0.0.1:22223"


struct MalcAPI2 {
    uint8_t access_type;
    std::pair<uint8_t, std::string> origin;
    std::pair<uint64_t, std::string> destination;
    uint8_t category;
    uint8_t index;
    std::vector<uint8_t> payload;

    // Default constructor
    MalcAPI2() = default;

    // Value constructor
    MalcAPI2(uint8_t access_type_,
             std::pair<uint8_t, std::string> origin_,
             std::pair<uint64_t, std::string> destination_,
             uint8_t category_,
             uint8_t index_,
             std::vector<uint8_t> payload_)
        : access_type(access_type_),
          origin(std::move(origin_)),
          destination(std::move(destination_)),
          category(category_),
          index(index_),
          payload(std::move(payload_))
    {}

    // Constructor with initializer list for payload
    MalcAPI2(uint8_t access_type_,
             std::pair<uint8_t, std::string> origin_,
             std::pair<uint64_t, std::string> destination_,
             uint8_t category_,
             uint8_t index_,
             std::initializer_list<uint8_t> payload_list)
        : access_type(access_type_),
          origin(std::move(origin_)),
          destination(std::move(destination_)),
          category(category_),
          index(index_),
          payload(payload_list)
    {}

    // Structured bindings support
    auto as_tuple() const {
        return std::tie(access_type, origin, destination, category, index, payload);
    }

    // Comparison operators
    bool operator==(const MalcAPI2& other) const {
        return as_tuple() == other.as_tuple();
    }

    bool operator!=(const MalcAPI2& other) const {
        return !(*this == other);
    }

    bool operator<(const MalcAPI2& other) const {
        return as_tuple() < other.as_tuple();
    }

    // Convert to string for debugging
    std::string to_string() const {
        std::ostringstream oss;
        oss << "MalcAPI2{access_type=" << +access_type
            << ", origin=(" << +origin.first << ",\"" << origin.second << "\")"
            << ", destination=(" << +destination.first << ",\"" << destination.second << "\")"
            << ", category=" << +category
            << ", index=" << +index
            << ", payload=[";
        for(size_t i = 0; i < payload.size(); ++i) {
            if(i > 0) oss << ", ";
            oss << +payload[i];
        }
        oss << "]}";
        return oss.str();
    }
};

namespace IPC {

using json = nlohmann::json;

inline void to_json(json& j, const MalcAPI2& api) {
    j = json{
        {"access_type", api.access_type},
        {"origin", { std::get<0>(api.origin), std::get<1>(api.origin) }},
        {"destination", { std::get<0>(api.destination), std::get<1>(api.destination) }},
        {"category", api.category},
        {"index", api.index},
        {"payload", api.payload}
    };
}

inline void from_json(const json& j, MalcAPI2& api) {
    api = MalcAPI2(
        j.at("access_type").get<uint8_t>(),
        { j.at("origin")[0].get<uint8_t>(), j.at("origin")[1].get<std::string>() },
        { j.at("destination")[0].get<uint64_t>(), j.at("destination")[1].get<std::string>() },
        j.at("category").get<uint8_t>(),
        j.at("index").get<uint8_t>(),
        j.at("payload").get<std::vector<uint8_t>>()
    );
}

  inline void send_api(const MalcAPI2& api, zmq::socket_t& socket) {
    json j;
    to_json(j, api);
    std::string payload = j.dump();
    zmq::message_t msg(payload.begin(), payload.end());
    socket.send(msg, zmq::send_flags::none);
  }

inline bool poll_and_process(zmq::socket_t& recv_socket, std::string& data, int timeout_ms = 0) {
    zmq::pollitem_t items[] = {
        { recv_socket, 0, ZMQ_POLLIN, 0 }
    };

    zmq::poll(items, 1, std::chrono::milliseconds(timeout_ms));

    if (items[0].revents & ZMQ_POLLIN) {
        zmq::message_t msg;
        recv_socket.recv(msg, zmq::recv_flags::none);
        data.assign(static_cast<const char*>(msg.data()), msg.size());
        return true;
    }
    return false;
}

}

#endif // _IPC_HELPERS_H_