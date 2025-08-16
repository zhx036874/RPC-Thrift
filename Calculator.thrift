/**************************************************************
 * @brief      Calculator Thrift 服务定义（扩展版）
 * @author     zhx
 * @date       2025-01-15
 * 
 * @note       定义计算器服务接口和自定义数据结构
 * @warning    修改后需要重新生成代码
 * 设计思路：
 * - 保持原有接口兼容性
 * - 添加自定义结构体支持
 * - 支持复杂数据传输
 **************************************************************/

namespace cpp calculator

// 除零异常（保持兼容）
exception DivisionByZeroException {
    1: string message
}

// 新增：操作类型枚举
enum OperationType {
    ADD = 1,
    SUBTRACT = 2,
    MULTIPLY = 3,
    DIVIDE = 4,
    POWER = 5,
    SQRT = 6
}

// 新增：计算请求结构体
struct CalculationRequest {
    1: required double num1,           // 第一个数字
    2: required double num2,           // 第二个数字
    3: required OperationType operation, // 操作类型
    4: optional string description,    // 描述信息
    5: optional i32 precision = 2      // 小数点精度，默认2位
}

// 新增：计算结果结构体
struct CalculationResult {
    1: required double result,         // 计算结果
    2: required OperationType operation, // 执行的操作
    3: required string timestamp,      // 时间戳
    4: optional string description,    // 描述信息
    5: required bool success          // 是否成功
}

// 新增：数学向量结构体
struct Vector2D {
    1: required double x,
    2: required double y,
    3: optional string label           // 向量标签
}

// 新增：向量运算结果
struct VectorResult {
    1: required Vector2D result,
    2: required string operation,
    3: required double magnitude,      // 向量的模长
    4: required double angle          // 向量的角度（弧度）
}

// Calculator 服务接口
service Calculator {
    // 原有方法（保持兼容）
    i32 add(1: i32 a, 2: i32 b),
    i32 subtract(1: i32 a, 2: i32 b),
    i32 multiply(1: i32 a, 2: i32 b),
    double divide(1: i32 a, 2: i32 b) throws (1: DivisionByZeroException ex),

    // 新增：使用自定义结构体的方法
    CalculationResult advancedCalculate(1: CalculationRequest request) 
        throws (1: DivisionByZeroException ex),
    
    // 批量计算
    list<CalculationResult> batchCalculate(1: list<CalculationRequest> requests),
    
    // 向量运算
    VectorResult vectorAdd(1: Vector2D v1, 2: Vector2D v2),
    VectorResult vectorSubtract(1: Vector2D v1, 2: Vector2D v2),
    double vectorDotProduct(1: Vector2D v1, 2: Vector2D v2),
    
    // 获取向量信息
    double getVectorMagnitude(1: Vector2D vector),
    double getVectorAngle(1: Vector2D vector)
}