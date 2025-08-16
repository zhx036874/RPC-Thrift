/**************************************************************
 * @brief      Advanced Custom Struct Test Client
 * @author     zhx
 * @date       2025-01-15
 * 
 * @note       Test custom struct functionality
 * @warning    Ensure server is running and method names match
 * Design approach:
 * - Call all custom struct related methods
 * - Use correct method names and parameters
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
        std::cout << "=== Advanced Custom Struct Test Client Connected ===" << std::endl;

        // Test 1: Advanced Calculate - Using correct method name
        std::cout << "\n=== Test advancedCalculate ===" << std::endl;
        
        CalculationRequest request;
        request.num1 = 25.5;
        request.num2 = 4.2;
        request.operation = OperationType::MULTIPLY;
        request.description = "Custom struct multiplication test";
        request.precision = 3;

        CalculationResult result;
        client.advancedCalculate(result, request);
        
        std::cout << "Calculation: " << request.num1 << " * " << request.num2 
                  << " = " << result.result << std::endl;
        std::cout << "Success: " << (result.success ? "Yes" : "No") << std::endl;
        std::cout << "Timestamp: " << result.timestamp << std::endl;
        std::cout << "Description: " << result.description << std::endl;

        // Test 2: Power Operation
        std::cout << "\n=== Test Power Operation ===" << std::endl;
        
        CalculationRequest powerReq;
        powerReq.num1 = 2.0;
        powerReq.num2 = 10.0;
        powerReq.operation = OperationType::POWER;
        powerReq.description = "2 to the power of 10";

        CalculationResult powerResult;
        client.advancedCalculate(powerResult, powerReq);
        
        std::cout << "2^10 = " << powerResult.result << std::endl;

        // Test 3: Batch Calculate
        std::cout << "\n=== Test batchCalculate ===" << std::endl;
        
        std::vector<CalculationRequest> requests;
        
        CalculationRequest req1, req2, req3;
        
        req1.num1 = 10; req1.num2 = 5; 
        req1.operation = OperationType::ADD;
        req1.description = "Batch addition";
        requests.push_back(req1);
        
        req2.num1 = 16; req2.num2 = 0; // Square root uses only num1
        req2.operation = OperationType::SQRT;
        req2.description = "Square root test";
        requests.push_back(req2);
        
        req3.num1 = 20; req3.num2 = 0; 
        req3.operation = OperationType::DIVIDE;
        req3.description = "Division by zero test";
        requests.push_back(req3);

        std::vector<CalculationResult> batchResults;
        client.batchCalculate(batchResults, requests);
        
        for (size_t i = 0; i < batchResults.size(); ++i) {
            const auto& res = batchResults[i];
            std::cout << "Batch result " << (i+1) << ": " << res.result 
                      << " [" << (res.success ? "SUCCESS" : "FAILED") << "] "
                      << "(" << res.description << ")" << std::endl;
        }

        // Test 4: Vector Operations
        std::cout << "\n=== Test Vector Operations ===" << std::endl;
        
        Vector2D v1, v2;
        v1.x = 3.0; v1.y = 4.0; v1.label = "Vector A";
        v2.x = 1.0; v2.y = 2.0; v2.label = "Vector B";
        
        // Vector addition
        VectorResult addResult;
        client.vectorAdd(addResult, v1, v2);
        std::cout << "Vector addition: (" << addResult.result.x << ", " 
                  << addResult.result.y << ")" << std::endl;
        std::cout << "Magnitude: " << addResult.magnitude << std::endl;
        
        // Vector dot product
        double dotProduct = client.vectorDotProduct(v1, v2);
        std::cout << "Dot product: " << dotProduct << std::endl;
        
        // Vector information
        double magnitude = client.getVectorMagnitude(v1);
        double angle = client.getVectorAngle(v1);
        std::cout << "Vector A magnitude: " << magnitude << std::endl;
        std::cout << "Vector A angle: " << angle << " radians" << std::endl;

        transport->close();
        
        std::cout << "\n=== All Custom Struct Tests Completed ===" << std::endl;
        std::cout << "Press Enter to exit..." << std::endl;
        std::cin.get();
        
    } catch (DivisionByZeroException& ex) {
        std::cout << "Division by zero exception: " << ex.message << std::endl;
        std::cout << "Press Enter to exit..." << std::endl;
        std::cin.get();
    } catch (TException& tx) {
        std::cout << "Thrift exception: " << tx.what() << std::endl;
        std::cout << "Press Enter to exit..." << std::endl;
        std::cin.get();
    }

    return 0;
}
