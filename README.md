## Comparative Execution Time and Performance Analysis

### Execution Time Results

Both the C and x86-64 assembly kernels were executed 20 times for each vector size using the same randomly generated single-precision floating-point values. Only the kernel execution time was measured, excluding memory allocation, vector initialization, correctness checking, and output display.

All execution times are expressed in milliseconds (ms).

| Vector Size | Debug C | Debug x86-64 | Release C | Release x86-64 |
|---|---:|---:|---:|---:|
| 2²⁰ | 2.110235 | 0.955850 | 1.030960 | 1.036515 |
| 2²⁴ | 33.820295 | 15.641740 | 15.852040 | 15.668780 |
| 2³⁰ | 2162.672285 | 992.544480 | 1070.174235 | 1046.588225 |

### Speedup Comparison

Speedup was calculated by dividing the average C execution time by the average x86-64 assembly execution time.

| Vector Size | Debug Speedup | Release Speedup |
|---|---:|---:|
| 2²⁰ | 2.2077x | 0.9946x |
| 2²⁴ | 2.1622x | 1.0117x |
| 2³⁰ | 2.1789x | 1.0225x |
| **Average** | **2.1829x** | **1.0096x** |

### Debug Mode Analysis

In Debug mode, the x86-64 assembly kernel consistently performed better than the C kernel across all three vector sizes, achieving an average speedup of approximately 2.18x and reducing execution time by approximately 54%.

This is likely because the C compiler performs minimal optimization in Debug mode, resulting in additional instructions and memory accesses. In comparison, the assembly kernel directly uses registers and scalar SIMD instructions such as `MOVSS`, `MULSS`, and `ADDSS` to perform the dot product efficiently.

### Release Mode Analysis

In Release mode, the execution times of the C and x86-64 assembly kernels were nearly identical. The assembly kernel achieved an average speedup of approximately 1.01x.

For the vector size of 2²⁰, the C kernel was slightly faster. However, for 2²⁴ and 2³⁰, the assembly kernel was slightly faster.

This demonstrates the effectiveness of compiler optimization. The optimized C kernel reduced its execution time by approximately 50–53% compared with Debug mode, allowing it to achieve performance comparable to handwritten assembly.

The small performance differences in Release mode may also be influenced by CPU scheduling, caching, memory access, and background processes.

### Effect of Vector Size

As the vector size increased, the execution time of both kernels also increased. This is consistent with the linear time complexity, O(n), of the dot product algorithm, since every corresponding element of vectors A and B must be multiplied and accumulated.

The machine successfully processed the largest vector size, 2³⁰, without reducing it to 2²⁸ or 2²⁹.

### Correctness and Floating-Point Accuracy

Both kernels passed the initial sanity check with an expected result of 70.0. Furthermore, the C and assembly kernels produced matching results in all 20 iterations for every vector size in both Debug and Release modes.

| Vector Size | Double-Precision Reference | C Result | x86-64 Result | Absolute Error vs. Reference |
|---|---:|---:|---:|---:|
| 2²⁰ | 482.846742 | 482.850586 | 482.850586 | 0.003843 |
| 2²⁴ | 1982.850238 | 1982.903931 | 1982.903931 | 0.053693 |
| 2³⁰ | 1659.391110 | 1662.345337 | 1662.345337 | 2.954227 |

Although both kernels produced identical results, small differences were observed when compared with the double-precision reference. These differences are caused by accumulated rounding errors associated with single-precision floating-point arithmetic.

Nevertheless, all assembly correctness checks against the C kernel passed.

### Conclusion

Based on the experimental results, handwritten x86-64 assembly provides a significant performance advantage over unoptimized C code in Debug mode. However, in Release mode, compiler optimization allows the C implementation to achieve nearly the same performance as assembly.

The experiment demonstrates that assembly language is not necessarily faster than optimized high-level languages, particularly for straightforward computational tasks such as the dot product. Both implementations successfully completed all required vector sizes and passed all correctness comparisons.

Video Link: https://drive.google.com/file/d/1HXNgKTViFaXkdcomtTnTRCYuImsQ4jSz/view?usp=sharing

Bacolod, Adrian 

NOTE:

Important files found in LBYARCH Project: main.c, kernel.c dotproduct.asm - two files calculate the dot product and the main runs the functions and the benchmarks and tests.
