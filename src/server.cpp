/**************************************************************
 * @brief      Thrift服务端程序
 * @author     zhx
 * @date       2025-01-15
 * 
 * @note       启动Calculator Thrift服务
 * @warning    需要链接thrift静态库
 * 设计思路：
 * - 创建服务处理器
 * - 配置传输和协议
 * - 启动服务监听
 **************************************************************/

#include "CalculatorHandler.h"
#include <thrift/protocol/TBinaryProtocol.h>
#include <thrift/server/TSimpleServer.h>
#include <thrift/transport/TServerSocket.h>
#include <thrift/transport/TBufferTransports.h>

using namespace apache::thrift;
using namespace apache::thrift::protocol;
using namespace apache::thrift::transport;
using namespace apache::thrift::server;

int main() {
    int port = 9090;
    
    // 创建服务处理器
    std::shared_ptr<CalculatorHandler> handler(new CalculatorHandler());
    std::shared_ptr<TProcessor> processor(new CalculatorProcessor(handler));
    
    // 创建传输层
    std::shared_ptr<TServerTransport> serverTransport(new TServerSocket(port));
    std::shared_ptr<TTransportFactory> transportFactory(new TBufferedTransportFactory());
    
    // 创建协议层
    std::shared_ptr<TProtocolFactory> protocolFactory(new TBinaryProtocolFactory());
    
    // 创建服务器
    TSimpleServer server(processor, serverTransport, transportFactory, protocolFactory);
    
    std::cout << "Calculator server listening on port " << port << std::endl;
    server.serve();
    
    return 0;
}