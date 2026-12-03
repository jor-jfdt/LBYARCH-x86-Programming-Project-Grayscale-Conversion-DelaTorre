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

### Performance Analysis

From the results of the 30 tests on each matrix size, an additional metric was computed: the average execution time per pixel. This metric is valid because `imgCvtGrayIntToDouble` operates unconditionally over a contiguous 1D memory buffer without data-dependent branching. Regardless of whether the input buffer contains randomized pixel values or uninitialized heap bytes, every element executes the exact same instruction sequence, costing the same number of CPU clock cycles on average per pixel. As shown in the table, as the image matrix size grew, the average execution time per pixel decreased from **3.57 ns** for a `10 x 10` image matrix down to **2.48 ns** for a `1000 x 1000` image.

As explained by Bryant and O'Hallaron (2015), *"the stack frames for most procedures are of fixed size, allocated at the beginning of the procedure."* Whether `imgCvtGrayIntToDouble` processes 100 pixels or 1,000,000 pixels, the stack frame allocation, register initialization, and `malloc` call happen only once at the beginning and end of the procedure, making the setup overhead constant per call. Consequently, as the pixel count increases, that constant setup time is divided across a much larger number of pixels, decreasing the average execution cost per pixel.

Another metric gathered was the average execution time using direct division (`divsd`) instead of precomputed reciprocal multiplication (`mulsd`) before storing the result. The results show that reciprocal multiplication is **2x to 4.5x faster** than division. This difference stems from how computer arithmetic hardware executes both operations (Patterson & Hennessy, 2020). Hardware multiplication can be performed in parallel because partial products can be generated independently and summed simultaneously using multiple adder trees. In contrast, division relies on iterative digit-recurrence algorithms such as restoring or non-restoring division which must execute sequentially step-by-step to resolve each quotient bit, resulting in significantly higher instruction latency.

## Screenshot of Output
<img width="785" height="234" alt="image" src="https://github.com/user-attachments/assets/151c1d15-7393-4177-b86b-83034bc8c0f1" />

## Demo Video in Youtube
[Unlisted Youtube Link ](https://youtu.be/sn2NTvuUfxM)

## Built With

- **Language:** C, Assembly

## References

- Bryant, R. E., & O'Hallaron, D. R. (2015). Computer Systems: A Programmer's Perspective (3rd ed., Chapter 3, Section 3.7: Procedures). 
- Pearson.Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2022). Introduction to Algorithms (4th ed., Chapter 16, Section 16.1: Aggregate Analysis). MIT Press.
- Intel Corporation. (2024). Intel® 64 and IA-32 Architectures Optimization Reference Manual (Order No. 248966).Microsoft. (2024). x64 Calling Convention. Microsoft Learn. https://learn.microsoft.com/en-us/cpp/build/x64-calling-convention
- Patterson, D. A., & Hennessy, J. L. (2020). Computer Organization and Design: The Hardware/Software Interface (6th ed., Chapter 3: Arithmetic for Computers). Morgan Kaufmann.
