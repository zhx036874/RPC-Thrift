///**************************************************************
// * @brief      Thrift客户端程序
// * @author     zhx
// * @date       2025-01-15
// *
// * @note       连接Calculator Thrift服务并调用方法
// * @warning    需要确保服务端已启动
// * 设计思路：
// * - 建立到服务端的连接
// * - 调用远程服务方法
// * - 处理异常情况
// **************************************************************/
//
//#include "../include/Calculator.h"
//#include <thrift/protocol/TBinaryProtocol.h>
//#include <thrift/transport/TSocket.h>
//#include <thrift/transport/TBufferTransports.h>
//#include <iostream>
//
//using namespace apache::thrift;
//using namespace apache::thrift::protocol;
//using namespace apache::thrift::transport;
//using namespace calculator;
//
//int main() {
//	std::shared_ptr<TSocket> socket(new TSocket("localhost", 9090));
//	std::shared_ptr<TTransport> transport(new TBufferedTransport(socket));
//	std::shared_ptr<TProtocol> protocol(new TBinaryProtocol(transport));
//
//	CalculatorClient client(protocol);
//
//	try {
//		transport->open();
//
//		std::cout << "Client connected to server" << std::endl;
//
//		// 测试加法
//		int32_t result = client.add(15, 10);
//		std::cout << "15 + 10 = " << result << std::endl;
//
//		// 测试减法
//		result = client.subtract(15, 10);
//		std::cout << "15 - 10 = " << result << std::endl;
//
//		// 测试乘法
//		result = client.multiply(15, 10);
//		std::cout << "15 * 10 = " << result << std::endl;
//
//		// 测试除法
//		double dresult = client.divide(15, 10);
//		std::cout << "15 / 10 = " << dresult << std::endl;
//
//		// 测试除零异常
//		try {
//			dresult = client.divide(15, 0);
//		}
//		catch (DivisionByZeroException& ex) {
//			std::cout << "Exception: " << ex.message << std::endl;
//		}
//
//		transport->close();
//	}
//	catch (TException& tx) {
//		std::cout << "ERROR: " << tx.what() << std::endl;
//	}
//
//	return 0;
//}





/**************************************************************
 * @brief      Thrift客户端程序
 * @author     zhx
 * @date       2025-01-15
 *
 * @note       连接Calculator Thrift服务并调用方法
 * @warning    需要确保服务端正在运行
 * 设计思路：
 * - 建立与服务端的连接
 * - 调用远程服务方法
 * - 处理异常情况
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

		std::cout << "Client connected to server" << std::endl;

		// 测试加法
		int32_t result = client.add(15, 10);
		std::cout << "15 + 10 = " << result << std::endl;

		// 测试减法
		result = client.subtract(15, 10);
		std::cout << "15 - 10 = " << result << std::endl;

		// 测试乘法
		result = client.multiply(15, 10);
		std::cout << "15 * 10 = " << result << std::endl;

		// 测试除法
		double dresult = client.divide(15, 10);
		std::cout << "15 / 10 = " << dresult << std::endl;

		// 测试除零异常
		try {
			dresult = client.divide(15, 0);
		}
		catch (DivisionByZeroException& ex) {
			std::cout << "Exception: " << ex.message << std::endl;
		}

		transport->close();

		std::cout << "\n=== 所有测试完成 ===" << std::endl;
		std::cout << "按任意键退出..." << std::endl;
		std::cin.get();  // 等待用户输入，防止窗口闪退
	}
	catch (TException& tx) {
		std::cout << "ERROR: " << tx.what() << std::endl;
		std::cout << "按任意键退出..." << std::endl;
		std::cin.get();  // 即使出错也等待用户输入
	}

	return 0;
}