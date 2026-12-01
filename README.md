# Grayscale Image Integer Converter

*Connecting C Language with Assembly*

## Description

This program is connects the C language with x86 using SASM. The main output of the program is to convert the 8-bit unsigned integer values from images and convert it to 64-bit double precision values.

## Benchmark Testing

| Size | Pixels | Avg Time per Pixel | Avg Time using MULSD | Avg Time using DIVSD | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 10 x 10 | 100 px | 3.57 ns | 0.000357 ms | 0.001397 ms | PASS |
| 100 x 100 | 10000 px | 2.59 ns | 0.025933 ms | 0.116320 ms | PASS |
| 1000 x 1000 | 1000000 px | 2.48 ns | 2.481730 ms | 4.635820 ms | PASS |

## Results Analysis

## Screenshot of Output
<img width="785" height="234" alt="image" src="https://github.com/user-attachments/assets/151c1d15-7393-4177-b86b-83034bc8c0f1" />

## Demo Video in Youtube
insert here later

## Built With

- **Language:** C, Assembly
