/**************************************************************
 * @brief      计算器服务实现类（完整版）
 * @author     zhx
 * @date       2025-01-15
 * 
 * @note       实现所有Thrift定义的方法
 * @warning    方法名必须与生成的接口完全一致
 * 设计思路：
 * - 实现所有基本和自定义结构体方法
 * - 确保方法签名与Thrift生成的接口匹配
 **************************************************************/

#ifndef CALCULATOR_HANDLER_H
#define CALCULATOR_HANDLER_H

#include "../include/Calculator.h"
#include <iostream>
#include <cmath>
#include <ctime>
#include <sstream>
#include <iomanip>

using namespace calculator;

class CalculatorHandler : public CalculatorIf {
private:
    // 获取当前时间戳
    std::string getCurrentTimestamp() {
        auto t = std::time(nullptr);
        auto tm = *std::localtime(&t);
        std::ostringstream oss;
        oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }

public:
    // 基本方法（保持兼容）
    int32_t add(const int32_t a, const int32_t b) override {
        std::cout << "add(" << a << ", " << b << ")" << std::endl;
        return a + b;
    }

    int32_t subtract(const int32_t a, const int32_t b) override {
        std::cout << "subtract(" << a << ", " << b << ")" << std::endl;
        return a - b;
    }

    int32_t multiply(const int32_t a, const int32_t b) override {
        std::cout << "multiply(" << a << ", " << b << ")" << std::endl;
        return a * b;
    }

    double divide(const int32_t a, const int32_t b) override {
        std::cout << "divide(" << a << ", " << b << ")" << std::endl;
        if (b == 0) {
            DivisionByZeroException ex;
            ex.message = "Division by zero!";
            throw ex;
        }
        return (double)a / b;
    }

    // 修正：使用正确的方法名 advancedCalculate
    void advancedCalculate(CalculationResult& _return, const CalculationRequest& request) override {
        std::cout << "advancedCalculate: " << request.num1 << " " 
                  << (int)request.operation << " " << request.num2 << std::endl;
        
        _return.operation = request.operation;
        _return.timestamp = getCurrentTimestamp();
        _return.description = request.description;
        _return.success = true;
        
        try {
            switch (request.operation) {
                case OperationType::ADD:
                    _return.result = request.num1 + request.num2;
                    break;
                case OperationType::SUBTRACT:
                    _return.result = request.num1 - request.num2;
                    break;
                case OperationType::MULTIPLY:
                    _return.result = request.num1 * request.num2;
                    break;
                case OperationType::DIVIDE:
                    if (request.num2 == 0) {
                        DivisionByZeroException ex;
                        ex.message = "Division by zero in advancedCalculate!";
                        throw ex;
                    }
                    _return.result = request.num1 / request.num2;
                    break;
                case OperationType::POWER:
                    _return.result = std::pow(request.num1, request.num2);
                    break;
                case OperationType::SQRT:
                    if (request.num1 < 0) {
                        _return.success = false;
                        _return.result = 0;
                        _return.description = "Cannot calculate sqrt of negative number";
                    } else {
                        _return.result = std::sqrt(request.num1);
                    }
                    break;
                default:
                    _return.success = false;
                    _return.result = 0;
                    _return.description = "Unknown operation";
            }
            
            // 应用精度设置
            if (request.__isset.precision) {
                double factor = std::pow(10.0, request.precision);
                _return.result = std::round(_return.result * factor) / factor;
            }
            
        } catch (const std::exception& e) {
            _return.success = false;
            _return.result = 0;
            _return.description = "Calculation error: " + std::string(e.what());
        }
    }

    // 批量计算
    void batchCalculate(std::vector<CalculationResult>& _return, 
                       const std::vector<CalculationRequest>& requests) override {
        std::cout << "batchCalculate: " << requests.size() << " requests" << std::endl;
        
        for (const auto& request : requests) {
            CalculationResult result;
            try {
                advancedCalculate(result, request);
                _return.push_back(result);
            } catch (const DivisionByZeroException& ex) {
                result.operation = request.operation;
                result.result = 0.0;
                result.timestamp = getCurrentTimestamp();
                result.description = "Error: " + ex.message;
                result.success = false;
                _return.push_back(result);
            }
        }
    }

    // 向量加法
    void vectorAdd(VectorResult& _return, const Vector2D& v1, const Vector2D& v2) override {
        std::cout << "vectorAdd: (" << v1.x << "," << v1.y << ") + (" 
                  << v2.x << "," << v2.y << ")" << std::endl;
        
        _return.result.x = v1.x + v2.x;
        _return.result.y = v1.y + v2.y;
        _return.operation = "Vector Addition";
        _return.magnitude = std::sqrt(_return.result.x * _return.result.x + 
                                     _return.result.y * _return.result.y);
        _return.angle = std::atan2(_return.result.y, _return.result.x);
    }

    // 向量减法
    void vectorSubtract(VectorResult& _return, const Vector2D& v1, const Vector2D& v2) override {
        std::cout << "vectorSubtract: (" << v1.x << "," << v1.y << ") - (" 
                  << v2.x << "," << v2.y << ")" << std::endl;
        
        _return.result.x = v1.x - v2.x;
        _return.result.y = v1.y - v2.y;
        _return.operation = "Vector Subtraction";
        _return.magnitude = std::sqrt(_return.result.x * _return.result.x + 
                                     _return.result.y * _return.result.y);
        _return.angle = std::atan2(_return.result.y, _return.result.x);
    }

    // 向量点积
    double vectorDotProduct(const Vector2D& v1, const Vector2D& v2) override {
        std::cout << "vectorDotProduct: (" << v1.x << "," << v1.y << ") · (" 
                  << v2.x << "," << v2.y << ")" << std::endl;
        return v1.x * v2.x + v1.y * v2.y;
    }

    // 获取向量模长
    double getVectorMagnitude(const Vector2D& vector) override {
        std::cout << "getVectorMagnitude: (" << vector.x << "," << vector.y << ")" << std::endl;
        return std::sqrt(vector.x * vector.x + vector.y * vector.y);
    }

    // 获取向量角度
    double getVectorAngle(const Vector2D& vector) override {
        std::cout << "getVectorAngle: (" << vector.x << "," << vector.y << ")" << std::endl;
        return std::atan2(vector.y, vector.x);
    }
};

#endif