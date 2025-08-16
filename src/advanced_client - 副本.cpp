/**************************************************************
 * @brief      自定义结构体测试客户端
 * @author     zhx
 * @date       2025-01-15
 * 
 * @note       专门测试自定义结构体功能
 * @warning    确保服务端正在运行且方法名匹配
 * 设计思路：
 * - 调用所有自定义结构体相关方法
 * - 使用正确的方法名和参数
 **************************************************************/

#include "../include/Calculator.h"
#include <thrift/protocol/TBinaryProtocol.h>
#include <thrift/transport/TSocket.h>
#include <thrift/transport/TBufferTransports.h>
#include <iostream>

using namespace apache::thrift;
using namespace apache::thrift::protocol;
using namespace apache::thrift::transport;
using namespace calculator;

int main() {
    std::shared_ptr<TSocket> socket(new TSocket("localhost", 9090));
    std::shared_ptr<TTransport> transport(new TBufferedTransport(socket));
    std::shared_ptr<TProtocol> protocol(new TBinaryProtocol(transport));

    CalculatorClient client(protocol);

    try {
        transport->open();
        std::cout << "=== 自定义结构体测试客户端已连接 ===" << std::endl;

        // 测试1：高级计算 - 使用正确的方法名
        std::cout << "\n=== 测试 advancedCalculate ===" << std::endl;
        
        CalculationRequest request;
        request.num1 = 25.5;
        request.num2 = 4.2;
        request.operation = OperationType::MULTIPLY;
        request.description = "测试自定义结构体乘法";
        request.precision = 3;

        CalculationResult result;
        client.advancedCalculate(result, request);
        
        std::cout << "计算: " << request.num1 << " * " << request.num2 
                  << " = " << result.result << std::endl;
        std::cout << "成功: " << (result.success ? "是" : "否") << std::endl;
        std::cout << "时间: " << result.timestamp << std::endl;
        std::cout << "描述: " << result.description << std::endl;

        // 测试2：幂运算
        std::cout << "\n=== 测试幂运算 ===" << std::endl;
        
        CalculationRequest powerReq;
        powerReq.num1 = 2.0;
        powerReq.num2 = 10.0;
        powerReq.operation = OperationType::POWER;
        powerReq.description = "2的10次方";

        CalculationResult powerResult;
        client.advancedCalculate(powerResult, powerReq);
        
        std::cout << "2^10 = " << powerResult.result << std::endl;

        // 测试3：批量计算
        std::cout << "\n=== 测试 batchCalculate ===" << std::endl;
        
        std::vector<CalculationRequest> requests;
        
        CalculationRequest req1, req2, req3;
        
        req1.num1 = 10; req1.num2 = 5; 
        req1.operation = OperationType::ADD;
        req1.description = "批量加法";
        requests.push_back(req1);
        
        req2.num1 = 16; req2.num2 = 0; // 开平方根只用num1
        req2.operation = OperationType::SQRT;
        req2.description = "开平方根";
        requests.push_back(req2);
        
        req3.num1 = 20; req3.num2 = 0; 
        req3.operation = OperationType::DIVIDE;
        req3.description = "除零测试";
        requests.push_back(req3);

        std::vector<CalculationResult> batchResults;
        client.batchCalculate(batchResults, requests);
        
        for (size_t i = 0; i < batchResults.size(); ++i) {
            const auto& res = batchResults[i];
            std::cout << "批量结果 " << (i+1) << ": " << res.result 
                      << " [" << (res.success ? "✓" : "✗") << "] "
                      << "(" << res.description << ")" << std::endl;
        }

        // 测试4：向量运算
        std::cout << "\n=== 测试向量运算 ===" << std::endl;
        
        Vector2D v1, v2;
        v1.x = 3.0; v1.y = 4.0; v1.label = "向量A";
        v2.x = 1.0; v2.y = 2.0; v2.label = "向量B";
        
        // 向量加法
        VectorResult addResult;
        client.vectorAdd(addResult, v1, v2);
        std::cout << "向量加法: (" << addResult.result.x << ", " 
                  << addResult.result.y << ")" << std::endl;
        std::cout << "模长: " << addResult.magnitude << std::endl;
        
        // 向量点积
        double dotProduct = client.vectorDotProduct(v1, v2);
        std::cout << "点积: " << dotProduct << std::endl;
        
        // 向量信息
        double magnitude = client.getVectorMagnitude(v1);
        double angle = client.getVectorAngle(v1);
        std::cout << "向量A模长: " << magnitude << std::endl;
        std::cout << "向量A角度: " << angle << " 弧度" << std::endl;

        transport->close();
        
        std::cout << "\n=== 所有自定义结构体测试完成 ===" << std::endl;
        std::cout << "按任意键退出..." << std::endl;
        std::cin.get();
        
    } catch (DivisionByZeroException& ex) {
        std::cout << "除零异常: " << ex.message << std::endl;
    } catch (TException& tx) {
        std::cout << "Thrift异常: " << tx.what() << std::endl;
    }

    return 0;
}
