#include <cstring>
#include <iostream>
#include <unistd.h>
#include <vector>

// [1] 안드로이드의 핵심 데이터 상자인 Parcel(택배 박스)을 순수 C++로 모사
// 데이터를 연속된 바이트 배열(char)로 일렬로 줄 세우는 원리를 배웁니다.
struct FakeParcel {
  std::vector<char> buffer; // 실제 데이터가 바이트 단위로 쌓이는 메모리 공간
  size_t readPos = 0;       // 데이터를 읽을 때 현재 가리키고 있는 위치(포인터)

  // 1. 정수(4바이트) 데이터를 기계어 바이트 배열로 변환해서 박스에 밀어넣기
  // (직렬화)
  void writeInt32(int32_t val) {
    char bytes[4];
    // 메모리 카피를 통해 정수(int32_t)의 실제 4바이트 값을 바이트 배열에 그대로
    // 복사
    std::memcpy(bytes, &val, 4);

    // 4바이트를 순서대로 벡터 버퍼에 push
    for (int i = 0; i < 4; ++i) {
      buffer.push_back(bytes[i]);
    }
  }

  // 2. 박스에서 정확히 4바이트를 꺼내어 원래의 정수 데이터로 복원하기
  // (역직렬화)
  int32_t readInt32() {
    // 남은 버퍼가 4바이트보다 작으면 읽기 실패 (0 반환)
    if (readPos + 4 > buffer.size())
      return 0;

    int32_t val;
    // 현재 readPos 위치부터 4바이트를 읽어서 정수 변수(val)의 메모리에 복사
    std::memcpy(&val, &buffer[readPos], 4);

    // 다음 데이터를 읽을 수 있도록 읽기 포인터를 4바이트만큼 전진
    readPos += 4;
    return val;
  }
};

// [2] 안드로이드 Binder RPC 인터페이스 규칙 (명령어 번호 정의)
enum BinderCode { TRANSACTION_ADD = 1, TRANSACTION_MULTIPLY = 2 };

// [3] 서비스를 제공하는 독립 주체: Server 역할
class NpuServer {
public:
  // 안드로이드 OS 내부의 'onTransact' 시스템 콜 인터페이스와 동일한 원리
  void onTransact(uint32_t code, FakeParcel &data, FakeParcel &reply) {
    std::cout << "[Server] 요청 수신 성공! 명령어 번호(Code): " << code
              << std::endl;

    if (code == TRANSACTION_ADD) {
      // 전달받은 data 상자에서 순서대로 정수 2개를 꺼냄 (역직렬화)
      int32_t a = data.readInt32();
      int32_t b = data.readInt32();
      std::cout << "[Server] 덧셈 연산 구동: " << a << " + " << b << std::endl;

      // 연산 결과를 결과 상자(reply)에 다시 담음 (직렬화)
      reply.writeInt32(a + b);
    } else if (code == TRANSACTION_MULTIPLY) {
      int32_t a = data.readInt32();
      int32_t b = data.readInt32();
      std::cout << "[Server] 곱셈 연산 구동: " << a << " * " << b << std::endl;

      reply.writeInt32(a * b);
    }
  }
};

// [4] 서비스를 요청하는 주체: Client 역할
int main() {
  std::cout << "=== [7주차 1단계] 쌩 C++ Parcel & IPC 메커니즘 시뮬레이션 ==="
            << std::endl;
  usleep(300000); // 시각적인 출력을 위해 0.3초 대기

  NpuServer server;

  // 시나리오: 클라이언트가 서버에게 "150 + 320"이라는 덧셈 연산을 요청하는 상황
  std::cout
      << "\n[Client] 데이터 포장 시작... (150과 320을 Parcel 상자에 넣는 중)"
      << std::endl;
  FakeParcel requestBox;
  requestBox.writeInt32(150); // 첫 번째 숫자 4바이트 직렬화
  requestBox.writeInt32(320); // 두 번째 숫자 4바이트 직렬화
  std::cout << "[Client] 포장 완료! 현재 전송 버퍼 크기: "
            << requestBox.buffer.size() << " 바이트" << std::endl;

  FakeParcel replyBox; // 서버가 결과를 담아줄 빈 상자 준비

  // 안드로이드의 진짜 통신 명령인 remote()->transact() 과정을 모사
  std::cout << "[Client] 가상 장벽을 넘어 transact() 명령을 서버로 던집니다!"
            << std::endl;
  usleep(500000); // 0.5초 대기

  // 명령어 코드(TRANSACTION_ADD)와 요청 상자, 결과 상자를 함께 전달
  server.onTransact(TRANSACTION_ADD, requestBox, replyBox);

  // 서버가 일을 마친 후, 결과 상자(replyBox)에서 정답 꺼내기
  usleep(500000);
  int32_t finalResult = replyBox.readInt32();
  std::cout << "\n[Client] Server로부터 결과 수신 완료!" << std::endl;
  std::cout << "[🏆 최종 정답]: " << finalResult << std::endl;

  std::cout << "\n=== 시뮬레이션 성공적 종료 ===" << std::endl;
  return 0;
}