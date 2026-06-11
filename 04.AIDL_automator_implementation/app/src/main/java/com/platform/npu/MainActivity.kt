package com.platform.npu

import androidx.appcompat.app.AppCompatActivity
import android.os.Bundle
import android.util.Log
import com.platform.npu.databinding.ActivityMainBinding

class MainActivity : AppCompatActivity() {

    private lateinit var binding: ActivityMainBinding

    // JNI 레이어 연결 선언
    external fun getNpuBinder(): android.os.IBinder
    external fun stringFromJNI(): String

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        binding = ActivityMainBinding.inflate(layoutInflater)
        setContentView(binding.root)

        binding.sampleText.text = stringFromJNI()

        try {
            // 1. JNI를 통해 밑바닥 C++ 레이어에 살아있는 PlatformNpuService 바인더 주소 획득!
            val nativeBinderToken = getNpuBinder()
            Log.d("PlatformNPU_Java", "[Kotlin] JNI로부터 바인더 토큰 수신 성공: $nativeBinderToken")

            // 2. AIDL 컴파일러가 만들어준 자바측 리모컨 통역사(Stub)에 토큰을 결합합니다.
            val npuService = IPlatformNpu.Stub.asInterface(nativeBinderToken)

            // 3. 🔥 [대망의 검증] 코틀린 화면에서 C++ 진짜 하드웨어 서비스 함수 원격 제어 호출!!
            Log.d("PlatformNPU_Java", "[Kotlin] 1. 전력 모드를 고성능 9번으로 셋팅 요청 명령 전달")
            npuService.setPowerMode(9)

            Log.d("PlatformNPU_Java", "[Kotlin] 2. 더미 텐서 배열 던져서 predict 추론 요청")
            val dummyTensor = intArrayOf(1, 2, 3, 4, 5)
            val resultCode = npuService.predict(dummyTensor)
            Log.d("PlatformNPU_Java", "[Kotlin] ➔ 추론 완료 결과 에러코드 수신: $resultCode")

        } catch (e: Exception) {
            Log.e("PlatformNPU_Java", "❌ 바인더 통신 중 크래시 발생: ${e.message}")
            e.printStackTrace()
        }
    }

    companion object {
        init {
            System.loadLibrary("platformservice")
        }
    }
}