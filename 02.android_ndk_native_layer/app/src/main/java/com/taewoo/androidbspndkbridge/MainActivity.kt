package com.taewoo.androidbspndkbridge

import android.os.Bundle
import androidx.appcompat.app.AppCompatActivity
import com.taewoo.androidbspndkbridge.databinding.ActivityMainBinding

class MainActivity : AppCompatActivity() {

    private lateinit var binding: ActivityMainBinding

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        binding = ActivityMainBinding.inflate(layoutInflater)
        setContentView(binding.root)

        // Example of a call to a native method
        binding.sampleText.text = stringFromJNI()
        binding.btnCalculate.setOnClickListener {
            val num1 = binding.etNum1.text.toString().toIntOrNull() ?: 0
            val num2 = binding.etNum2.text.toString().toIntOrNull() ?: 0
//            val result = addNumbers(num1, num2)
//            binding.tvResult.text = "C++ 연산 결과: $result"

            val historyObj = getCalcResultNative(num1, num2)

            // 화면에 구조체 데이터 폭격!
            binding.tvResult.text = """
                    [C++ 구조체 수신 성공]
                    첫 번째 입력: ${historyObj.inputA}
                    두 번째 입력: ${historyObj.inputB}
                    결과값 합계: ${historyObj.sum}
            """.trimIndent()
        }
    }

    /**
     * A native method that is implemented by the 'androidbspndkbridge' native library,
     * which is packaged with this application.
     */
    external fun stringFromJNI(): String

    external fun addNumbers(a: Int, b: Int): Int

    external fun getCalcResultNative(a: Int, b: Int): CalcHistory

    companion object {
        // Used to load the 'androidbspndkbridge' library on application startup.
        init {
            System.loadLibrary("androidbspndkbridge")
        }
    }
}