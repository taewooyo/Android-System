package com.taewoo.androidbspndkbridge

data class Detection(
    val label: String,
    val score: Float,
    val x: Int,
    val y: Int
)
