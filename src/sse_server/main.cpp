#include <iostream>
#include <mutex>
#include "httplib.h"

using namespace httplib;

int main() {
    Server svr;

    svr.Get("/sse", [](const Request& /*req*/, Response& res) {
        static int count = 0;
        std::mutex mtx;
        std::lock_guard<std::mutex> lock(mtx);
        count = 0; // 重新开始计数

        // 1. 设置必要的响应头
        // Content-Type 必须为 text/event-stream
        res.set_header("Content-Type", "text/event-stream");
        res.set_header("Cache-Control", "no-cache");
        res.set_header("Connection", "keep-alive");

        // 2. 使用分块传输编码 (Chunked Transfer Encoding)
        // 这是实现 SSE 的关键
        res.set_chunked_content_provider(
            "text/plain", // 内容类型
            [](size_t /*offset*/, httplib::DataSink &sink) {
                std::string data = "data: Message " + std::to_string(++count) + "\n\n";

                // 将数据写入 sink
                if (!sink.write(data.c_str(), data.size())) {
                    // 写入失败，通常意味着客户端已断开连接
                    return false;
                }

                // 模拟延迟
                std::this_thread::sleep_for(std::chrono::seconds(1));

                return count < 5; // 发送 5次退出
            }
        );
    });

    std::cout << "Server is running on http://localhost:18081/sse" << std::endl;
    svr.listen("localhost", 18081);
    return 0;
}