/**************************************************************
 * @brief      计算器服务实现类
 * @author     zhx
 * @date       2025-01-15
 * 
 * @note       继承自生成的Calculator接口
 * @warning    需要实现所有虚函数
 * 设计思路：
 * - 实现Calculator接口的所有方法
 * - 处理除零异常
 * - 提供基本的四则运算功能
 **************************************************************/

#ifndef CALCULATOR_HANDLER_H
#define CALCULATOR_HANDLER_H

#include "../include/Calculator.h"
#include <iostream>

using namespace calculator;

class CalculatorHandler : public CalculatorIf {
public:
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
};

#endif