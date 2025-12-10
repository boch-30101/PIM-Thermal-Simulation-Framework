/*
 *  gpt2.c
 *
 *  This is a C implementation of the GPT-2 small model with 124M parameters.
 *  It is designed to run basically on a CPU, while offloading some accelerator
 *  functions (e.g., GEMV, etc.) to single 8Gb GDDR6-AiM chip.
 *
 *  The output values should be able to be loaded by the CPU after the
 *  offloaded operations are finished. Performance is dependent on the
 *  relationship between the unrolling factor of the inner loop and cache
 *  queue size/bandwidth.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// #define DUMMY_ALADDIN
#ifndef DUMMY_ALADDIN
#include "aladdin_sys_connection.h"
#include "aladdin_sys_constants.h"
#endif

/**
 *  Some useful types
 */
typedef int i32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct {
    f32 *dat;
    i32 rows;
    i32 cols;
} Matrix;

typedef float DATA_TYPE;
/* --- */

/**
 *  Some useful symbolic constants
 */
/*
 *  Configure which prompt type to use
 *    RAND_PROMPT_LTYPE -- use a long type prompt (default, <=100 tokens)
 *    RAND_PROMPT_STYPE -- use a short type prompt (3 tokens)
 */
#define RAND_PROMPT_LTYPE
// #define RAND_PROMPT_STYPE

#define AIM_BITLEN          16

#define NUM_CH              2
#define NUM_BK              16
#define NUM_PU              (NUM_CH * NUM_BK)
#define NUM_BG              4

#define AIM_MAT_PER_PU      4
#define AIM_VEC_PER_PU      1

#define AIM_MAT_MAXLEN      1024
#define AIM_VEC_MAXLEN      1024

#define AIM_MATRIX_SIZE     (AIM_MAT_MAXLEN * AIM_MAT_PER_PU)
#define AIM_VECTOR_SIZE     (AIM_VEC_MAXLEN * AIM_VEC_PER_PU)

#define AIM_CYCLES_WRGB     140
#define AIM_CYCLES_WRBIAS   21
#define AIM_CYCLES_MACAB    150
#define AIM_CYCLES_AF       24
#define AIM_CYCLES_RDAF     23
#define AIM_CYCLES_RDMAC    25
#define AIM_CYCLES_EWMUL    145

#define IN_SIZE             1
#define OUT_SIZE            1

#define NUM_HEADS           12
#define NUM_LAYERS          12

#define BATCH_SIZE          1
#define TOTAL_EPOCHS        1

#define EMBEDDING_SIZE      768
#define QKV_SPLIT_SIZE      (EMBEDDING_SIZE / NUM_HEADS)

#define VOCAB_SIZE          5e4
#define WTE_ROWS            50257
#define WPE_ROWS            1024

#define LAYER_NORM_SIZE     EMBEDDING_SIZE
#define PROJ_SIZE           EMBEDDING_SIZE
#define ATTENTION_SIZE      (EMBEDDING_SIZE * 3)
#define FCL_SIZE            (EMBEDDING_SIZE * 4)
/* --- */

/**
 *  External variables
 */
void *memory;
void *memory_top;
char *bpe;
FILE *fp;

i32 DIM, NLAYER, NHEAD;
i32 tk_done;
i32 num_total_tokens;
i32 tmp, zz;
i32 best_outi;

Matrix *layer_weights;
/* --- */

#ifdef DUMMY_ALADDIN
void mapArrayToAccelerator(int n, const char *s, float *p, size_t len) {}
void invokeAcceleratorAndBlock(int n) {}
#endif

/**
 *  GDDR6-AiM accelerator functions
 *
 *	LLVM_tracer automatically counts the number of this function called. Then,
 *	gem5-Aladdin simulator calculates the result reflecting the number of this
 *	function called.
 *
 * 	WARNING: Do not change the function name!
 */
/* WRGB (WRITE GLOBAL BUFFER) */
void wr_gb(DATA_TYPE *in, DATA_TYPE *out) {
	out[0] = in[0];
}

/* WRBIAS (WRITE BIAS) */
void wr_bias(DATA_TYPE *in, DATA_TYPE *out) {
	out[0] = in[0];
}

/* MACAB (MULTIPLY AND ACCUMULATE ALL BANKS) */
void mac_abk(DATA_TYPE *in, DATA_TYPE *out) {
	out[0] = in[0];
}

/* AF (ACTIVATION FUNCTION) */
void do_af(DATA_TYPE *in, DATA_TYPE *out) {
	out[0] = in[0];
}

/* RDAF (READ ACTIVATION FUNCTION RESULT REGISTER) */
void rd_af(DATA_TYPE *in, DATA_TYPE *out) {
	out[0] = in[0];
}

/* RDMAC (READ MAC RESULT REGISTER) */
void rd_mac(DATA_TYPE *in, DATA_TYPE *out) {
	out[0] = in[0];
}

/* EWMUL (ELEMENT-WISE MULTIPLY) */
void ewmul(DATA_TYPE *in, DATA_TYPE *out) {
	out[0] = in[0];
}
/* --- GDDR6-AiM accelerator functions end --- */

/**
 *  GDDR6-AiM offloaded workload functions
 *
 *  Accelerator function, which is offloaded from the CPU to the accelerator.
 *	The label of each loop is used to calculate the number of cycles for
 *	each operation. The loop unrolling factor of the loops should be
 *	defined in the .cfg file.
 */
void aim_wrgb(DATA_TYPE *in, DATA_TYPE *out) {
L1:	for (i32 i = 0; i < 1; i++) {
L2:		for (i32 j = 0; j < 1; j++) {
			/*
			 *	An execution block of one instruction. 'k' defines the
			 *	required clock cycles to execute the instruction. The number
			 *	of clock cycles is 1 (i.e., single cycle) for all instructions
			 *	in gem5-Aladdin by default. To simulate multi-cycle
			 *	instructions, we use a loop.
			 */
L3:			for (i32 k = 0; k < AIM_CYCLES_WRGB; k++) {
L4:				for (i32 l = 0; l < 1; l++) {
                    wr_gb(&(in[0]), &(out[0]));
				}
			}
        }
    }
}

void aim_wrbias(DATA_TYPE *in, DATA_TYPE *out) {
L5:	for (i32 i = 0; i < 1; i++) {
L6:		for (i32 j = 0; j < 1; j++) {
L7:			for (i32 k = 0; k < AIM_CYCLES_WRBIAS; k++) {
L8:				for (i32 l = 0; l < 1; l++) {
                    wr_bias(&(in[0]), &(out[0]));
				}
			}
        }
    }
}

void aim_macab(DATA_TYPE *in, DATA_TYPE *out) {
L9:	for (i32 i = 0; i < 1; i++) {
L10:	for (i32 j = 0; j < 1; j++) {
L11:		for (i32 k = 0; k < AIM_CYCLES_MACAB; k++) {
L12:			for (i32 l = 0; l < 1; l++) {
                    mac_abk(&(in[0]), &(out[0]));
                }
            }
        }
    }
}

void aim_af(DATA_TYPE *in, DATA_TYPE *out) {
L13:for (i32 i = 0; i < 1; i++) {
L14:	for (i32 j = 0; j < 1; j++) {
L15:		for (i32 k = 0; k < AIM_CYCLES_AF; k++) {
L16:			for (i32 l = 0; l < 1; l++) {
                    do_af(&(in[0]), &(out[0]));
                }
            }
        }
    }
}

void aim_rdaf(DATA_TYPE *in, DATA_TYPE *out) {
L17:for (i32 i = 0; i < 1; i++) {
L18:	for (i32 j = 0; j < 1; j++) {
L19:		for (i32 k = 0; k < AIM_CYCLES_RDAF; k++) {
L20:			for (i32 l = 0; l < 1; l++) {
                    rd_af(&(in[0]), &(out[0]));
                }
            }
        }
    }
}

void aim_rdmac(DATA_TYPE *in, DATA_TYPE *out) {
L21:for (i32 i = 0; i < 1; i++) {
L22:	for (i32 j = 0; j < 1; j++) {
L23:		for (i32 k = 0; k < AIM_CYCLES_RDMAC; k++) {
L24:			for (i32 l = 0; l < 1; l++) {
                    rd_mac(&(in[0]), &(out[0]));
                }
            }
        }
    }
}

void aim_ewmul(DATA_TYPE *in, DATA_TYPE *out) {
L25:for (i32 i = 0; i < 1; i++) {
L26:	for (i32 j = 0; j < 1; j++) {
L27:		for (i32 k = 0; k < AIM_CYCLES_EWMUL; k++) {
L28:			for (i32 l = 0; l < 1; l++) {
                    ewmul(&(in[0]), &(out[0]));
                }
            }
        }
    }
}
/* --- GDDR6-AiM offloaded workload functions end --- */

/**
 *  Basic matrix math library
 */
/* A matrix is just a 2D vector of floats with rows and columns */
Matrix NewMatrix(i32 rows, i32 cols, i32 reuse) {
    f32 *a = memory;

    memory += (tmp = 4 * rows * cols);
    memset(a, 0, tmp * reuse);
    Matrix out = {a, rows, cols};

    return out;
}

/* Divide by a constant */
Matrix divide_const(Matrix a, f32 k) {
    for (i32 i = 0; i < a.rows * a.cols; i++) {
        f32 b = a.dat[i];
        a.dat[i] = b / k;
    }
    return a;
}

/* Add a constant */
Matrix add_const(Matrix a, f32 k) {
    for (i32 i = 0; i < a.rows * a.cols; i++) {
        f32 b = a.dat[i];
        a.dat[i] = b + k;
    }
    return a;
}

/* Square root each entry */
Matrix mat_isqrt(Matrix a, f32 k) {
    for (i32 i = 0; i < a.rows * a.cols; i++) {
        f32 b = a.dat[i];
        a.dat[i] = 1. / sqrt(b);
    }
    return a;
}

/* Exponetiate each entry */
Matrix mat_exp(Matrix a, f32 k) {
    for (i32 i = 0; i < a.rows * a.cols; i++) {
        f32 b = a.dat[i];
        a.dat[i] = exp(b);
    }
    return a;
}

/* Copy the first column to every column */
Matrix broadcast(Matrix a, f32 k) {
    for (i32 i = 0; i < a.rows * a.cols; i++) {
        // f32 b = a.dat[i];
        a.dat[i] = a.dat[(i / a.cols) * a.cols];
    }
    return a;
}

/*
 *  Tril returns the lower triangular part of the matrix (2-D tensor) or batch
 *  of input matrices, setting the other elements of the result tensor to 0
 *
 *  For example, if we have a 3 x 3 matrix, tril() returns:
 *      a   b   c        exp(a/8) exp(b/8) exp(c/8)
 *      d   e   f   ->      0     exp(e/8) exp(f/8)
 *      g   h   i           0        0     exp(i/8)
 */
Matrix tril(Matrix a, f32 k) {
    for (i32 i = 0; i < a.rows * a.cols; i++) {
        f32 b = a.dat[i];
        a.dat[i] = (i / k < i % (i32)k) ? 0 : exp(b / 8);
    }
    return a;
}

/* GELU is the activation function used for transformers */
Matrix GELU(Matrix a, f32 k) {
    for (i32 i = 0; i < a.rows * a.cols; i++) {
        f32 b = a.dat[i];
        a.dat[i] = b / 2 * (1 + tanh(.7978845 * (b + .044715 * b * b * b)));
    }
    return a;
}

/* Add two matrices together */
Matrix add(Matrix a, Matrix b) {
    for (i32 i = 0; i < a.rows * a.cols; i++) {
        a.dat[i] = a.dat[i] + b.dat[i];
    }
    return a;
}

/* Multiply two matrices together */
Matrix multiply(Matrix a, Matrix b) {
    for (i32 i = 0; i < a.rows * a.cols; i++) {
        a.dat[i] = a.dat[i] * b.dat[i];
    }
    return a;
}

/* Divide the first matrix by the second */
Matrix divide(Matrix a, Matrix b) {
    for (i32 i = 0; i < a.rows * a.cols; i++) {
        a.dat[i] = a.dat[i] / b.dat[i];
    }
    return a;
}

/*
 *  add_tile() and multiply_tile() are two functions that are used to support
 *  tiling: add or multiply one matrix by the first column of a second. To do
 *  this tiling, do not operate on b.dat[i]. Instead, re-index with what you
 *  want and then just stick a; there to drop the actual b.dat[i].
 */
Matrix add_tile(Matrix a, Matrix b) {
    for (i32 i = 0; i < a.rows * a.cols; i++) {
        a.dat[i] = a.dat[i] + b.dat[i % a.cols];
    }
    return a;
}

Matrix multiply_tile(Matrix a, Matrix b) {
    for (i32 i = 0; i < a.rows * a.cols; i++) {
        a.dat[i] = a.dat[i] * b.dat[i % a.cols];
    }
    return a;
}

/*
 *  Compute the sum of the rows in a matrix, populating each row with the same
 *  sum
 */
Matrix sum(Matrix a) {
    Matrix out = NewMatrix(a.rows, a.cols, 1);

    for (i32 i = 0; i < a.rows * a.cols; i++) {
        out.dat[(i / a.cols) * a.cols] += a.dat[i];
    }
    broadcast(out, 0);

    return out;
}

/* Transpose a matrix flipping the rows and columns */
Matrix transpose(Matrix a) {
    Matrix out = NewMatrix(a.cols, a.rows, 1);

    for (i32 i = 0; i < a.rows * a.cols; i++) {
        out.dat[i % a.cols * a.rows + i / a.cols] = a.dat[i];
    }
    return out;
}
/* --- Basic matrix math library end --- */

/**
 *  Fast matrix multiplication
 */
/*
 *  Efficient incremental matrix multiplication. This function computes the
 *  product of two matrices, following optimizations below:
 *      1. Instead of multiplying A by B, do A by transpose(B). This keeps the
 *         reads out of the B matrix in sequential order which helps cache
 *         efficiency.
 *      2. Instaed of performing the product all at once, block it into 4 x 4
 *         inner computations which again is much more cache efficient.
 *      3. Reuse computation from prior runs, and only fill in the "new" rows
 *         that weren't populated the prior run through the model.
 */
Matrix matmul_t_fast(Matrix a, Matrix b) {
    Matrix out = NewMatrix(a.rows, b.rows, !tk_done);

    for (i32 i = tk_done; i < num_total_tokens; i++) {
        for (i32 j = 0; j < b.rows; j += 4) {
            for (i32 k = 0; k < a.cols; k += 4) {
                for (i32 k2 = 0; k2 < 4; k2++) {
                    for (i32 j2 = 0; j2 < 4; j2++) {
                        out.dat[i * b.rows + j + j2] += \
                            a.dat[i * a.cols + k + k2] * \
                            b.dat[(j + j2) * b.cols + k + k2];
                    }
                }
            }
        }
    }

    /* Clone the matrix so that we don't clobber our prior computation */
    return add(NewMatrix(out.rows, out.cols, 1), out);
}
/* --- Fast matrix multiplication end --- */

/**
 *  Neural network layers
 */
/*
 *  Take a slice out of a larger matrix and return a new matrix with the given
 *  shape
 */
Matrix slice(Matrix a, i32 b, i32 rows, i32 cols) {
    Matrix out = {a.dat + b * rows, rows, cols};
    return out;
}

/*
 *  A somewhat weird unary operator that computes the "layernorm" operator.
 *  Exactly what it does doesn't matter.
 */
Matrix LayerNorm(Matrix a, i32 i) {
    Matrix b = add(a, divide_const(sum(a), -a.cols));
    Matrix k = divide_const(sum(multiply(add(                                 \
                    NewMatrix(b.rows, b.cols, 1), b), b)), b.cols - 1);
    Matrix out = add_tile(multiply_tile(multiply(add(                         \
                     NewMatrix(b.rows, b.cols, 1), b),                        \
                     mat_isqrt(add_const(k, 1e-5), 0)),                       \
                     layer_weights[i + 1]), layer_weights[i]);

    return out;
}
/* --- Neural network layers end --- */

/**
 *  Weight loading
 */
/* Read a weight matrix out of the data file into memory */
Matrix read_matrix(i32 rows, i32 cols) {
    rows += !rows;      /* if rows == 0 then load at least one row */
    cols += !cols;      /* if cols == 0 then load at least one col */

    Matrix a = NewMatrix(rows, cols, 1);

    /*
     *  It's already stored as float on the disk. Just load the weights. This
     *  assumes the system or the machine is little endian.
     */
    i32 ret;
    ret = fread(a.dat, tmp, 1, fp);
    ret += 1;

    /* Matrix multiply assumes transposed weights */
    return transpose(a);
}
/* --- Weight loading end --- */

/**
 *  Byte pair encoding
 */
/*
 *  Byte Pair Encoding (BPE) is a simple data compression technique that
 *  iteratively replaces the most frequent pair of bytes in a sequence with
 *  a single, unused byte. This function takes a single word and produces the
 *  tokenization of that word.
 *
 *  Optimization: an exponential-time algorithm; for every token we know about,
 *  see if it fits in the first position. If it does, see what the cost of
 *  tokenizing the rest of the word would be. Return the first token that has
 *  the lowest overall cost.
 */
i32 fix(char *out) {
    if (!*out) {
        return 0;
    }

    i32 result = 1e9;
    i32 best_i = 0;
    for (i32 i = 0; i < VOCAB_SIZE; i++) {
        if (bpe[999 * i] && strncmp(bpe + 999 * i, out,                       \
                            tmp = strlen(bpe + 999 * i)) == 0) {
            i32 sub_cost = fix(out + tmp) + i + 1e7;
            if (sub_cost < result) {
                result = sub_cost;
                best_i = i;
            }
        }
    }
    best_outi = best_i;

    return result;
}

/*
 *  Given the ability to byte-pair encode a single word, this encodes a
 *  sentence by splitting it into individual words, and tokenizing each word
 *  separately
 */
i32 *tokenize(char *seq, i32 *result) {
    char out[1000];

    i32 i = 0;
    while (seq[i]) {
        i32 j = i++;

        while ((47 < seq[i] && seq[i] < 58) || 64 < seq[i]) {
            fflush(stdout);
            i++;
        }

        strcpy(out, seq + j);
        out[i - j] = 0;
        fflush(stdout);

        i32 k = 0;
        while (out[k]) {
            fix(out + k);
            char *ntok = bpe + best_outi * 999;
            k += strlen(ntok);
            *result++ = best_outi;
        }
    }

    return result;
}
/* --- Byte pair encoding end --- */

/**
 *  GDDR6-AiM accelerator-specific functions
 */
void aim_linear_gelu_gpt2(Matrix a, Matrix b, Matrix c) {
    DATA_TYPE *in, *out;
    i32 batch_size = BATCH_SIZE;
    i32 col_tile = (EMBEDDING_SIZE / AIM_MAT_MAXLEN)                          \
                   + ((EMBEDDING_SIZE % AIM_MAT_MAXLEN) != 0);
    i32 row_tile = (FCL_SIZE / NUM_PU) + ((FCL_SIZE % NUM_PU) != 0);

    in = (DATA_TYPE *)malloc(sizeof(DATA_TYPE) * IN_SIZE * IN_SIZE);
    out = (DATA_TYPE *)malloc(sizeof(DATA_TYPE) * OUT_SIZE * OUT_SIZE);

    for (i32 i = 0; i < batch_size; i++) {
        for (i32 j = 0; j < col_tile; j++) {
#ifdef LLVM_TRACE
            aim_wrgb(in, out);
#else
            mapArrayToAccelerator(
                16777216,
                "in",
                &(in[0]),
                sizeof(DATA_TYPE) * IN_SIZE * IN_SIZE);
            mapArrayToAccelerator(
                16777216,
                "out",
                &(out[0]),
                sizeof(DATA_TYPE) * OUT_SIZE * OUT_SIZE);
            invokeAcceleratorAndBlock(16777216);
#endif
            for (i32 k = 0; k < row_tile; k++) {
#ifdef LLVM_TRACE
                aim_wrbias(in, out);
#else
                mapArrayToAccelerator(
                    16777216,
                    "in",
                    &(in[0]),
                    sizeof(DATA_TYPE) * IN_SIZE * IN_SIZE);
                mapArrayToAccelerator(
                    16777216,
                    "out",
                    &(out[0]),
                    sizeof(DATA_TYPE) * OUT_SIZE * OUT_SIZE);
                invokeAcceleratorAndBlock(16777216);
#endif
#ifdef LLVM_TRACE
                aim_macab(in, out);
#else
                mapArrayToAccelerator(
                    16777216,
                    "in",
                    &(in[0]),
                    sizeof(DATA_TYPE) * IN_SIZE * IN_SIZE);
                mapArrayToAccelerator(
                    16777216,
                    "out",
                    &(out[0]),
                    sizeof(DATA_TYPE) * OUT_SIZE * OUT_SIZE);
                invokeAcceleratorAndBlock(16777216);
#endif
                if (j == (col_tile - 1)) {
#ifdef LLVM_TRACE
                    aim_af(in, out);
#else
                    mapArrayToAccelerator(
                        16777216,
                        "in",
                        &(in[0]),
                        sizeof(DATA_TYPE) * IN_SIZE * IN_SIZE);
                    mapArrayToAccelerator(
                        16777216,
                        "out",
                        &(out[0]),
                        sizeof(DATA_TYPE) * OUT_SIZE * OUT_SIZE);
                    invokeAcceleratorAndBlock(16777216);
#endif
#ifdef LLVM_TRACE
                    aim_rdaf(in, out);
#else
                    mapArrayToAccelerator(
                        16777216,
                        "in",
                        &(in[0]),
                        sizeof(DATA_TYPE) * IN_SIZE * IN_SIZE);
                    mapArrayToAccelerator(
                        16777216,
                        "out",
                        &(out[0]),
                        sizeof(DATA_TYPE) * OUT_SIZE * OUT_SIZE);
                    invokeAcceleratorAndBlock(16777216);
#endif
                } else {
#ifdef LLVM_TRACE
                    aim_rdmac(in, out);
#else
                    mapArrayToAccelerator(
                        16777216,
                        "in",
                        &(in[0]),
                        sizeof(DATA_TYPE) * IN_SIZE * IN_SIZE);
                    mapArrayToAccelerator(
                        16777216,
                        "out",
                        &(out[0]),
                        sizeof(DATA_TYPE) * OUT_SIZE * OUT_SIZE);
                    invokeAcceleratorAndBlock(16777216);
#endif
                }
            }
        }
    }

    free(in);
    free(out);
}

void aim_linear_gpt2(Matrix a, Matrix b, Matrix c, int opt) {
    DATA_TYPE *in, *out;
    i32 batch_size = BATCH_SIZE;
    i32 col_tile = 1, row_tile = 1;

    if (opt == 0) {             /* Attention */
        col_tile = (EMBEDDING_SIZE / AIM_MAT_MAXLEN)                          \
                   + ((EMBEDDING_SIZE % AIM_MAT_MAXLEN) != 0);
        row_tile = (ATTENTION_SIZE / NUM_PU)                                  \
                   + ((ATTENTION_SIZE % NUM_PU) != 0);
    } else if (opt == 1) {      /* Projection */
        col_tile = (EMBEDDING_SIZE / AIM_MAT_MAXLEN)                          \
                   + ((EMBEDDING_SIZE % AIM_MAT_MAXLEN) != 0);
        row_tile = (PROJ_SIZE / NUM_PU) + ((PROJ_SIZE % NUM_PU) != 0);
    } else if (opt == 2) {      /* Final layer #2: Fully-connected layer */
        col_tile = (FCL_SIZE / AIM_MAT_MAXLEN)                                \
                   + ((FCL_SIZE % AIM_MAT_MAXLEN) != 0);
        row_tile = (EMBEDDING_SIZE / NUM_PU)                                  \
                   + ((EMBEDDING_SIZE % NUM_PU) != 0);
    } else if (opt == 3) {      /* Output token probabilities (logits) */
        col_tile = (EMBEDDING_SIZE / AIM_MAT_MAXLEN)                          \
                   + ((EMBEDDING_SIZE % AIM_MAT_MAXLEN) != 0);
        row_tile = (WTE_ROWS / NUM_PU)                                  \
                   + ((WTE_ROWS % NUM_PU) != 0);
    }

    in = (DATA_TYPE *)malloc(sizeof(DATA_TYPE) * IN_SIZE * IN_SIZE);
    out = (DATA_TYPE *)malloc(sizeof(DATA_TYPE) * OUT_SIZE * OUT_SIZE);

    for (i32 i = 0; i < batch_size; i++) {
        for (i32 j = 0; j < col_tile; j++) {
#ifdef LLVM_TRACE
            aim_wrgb(in, out);
#else
            mapArrayToAccelerator(
                16777216,
                "in",
                &(in[0]),
                sizeof(DATA_TYPE) * IN_SIZE * IN_SIZE);
            mapArrayToAccelerator(
                16777216,
                "out",
                &(out[0]),
                sizeof(DATA_TYPE) * OUT_SIZE * OUT_SIZE);
            invokeAcceleratorAndBlock(16777216);
#endif
            for (i32 k = 0; k < row_tile; k++) {
#ifdef LLVM_TRACE
                aim_wrbias(in, out);
#else
                mapArrayToAccelerator(
                    16777216,
                    "in",
                    &(in[0]),
                    sizeof(DATA_TYPE) * IN_SIZE * IN_SIZE);
                mapArrayToAccelerator(
                    16777216,
                    "out",
                    &(out[0]),
                    sizeof(DATA_TYPE) * OUT_SIZE * OUT_SIZE);
                invokeAcceleratorAndBlock(16777216);
#endif
#ifdef LLVM_TRACE
                aim_macab(in, out);
#else
                mapArrayToAccelerator(
                    16777216,
                    "in",
                    &(in[0]),
                    sizeof(DATA_TYPE) * IN_SIZE * IN_SIZE);
                mapArrayToAccelerator(
                    16777216,
                    "out",
                    &(out[0]),
                    sizeof(DATA_TYPE) * OUT_SIZE * OUT_SIZE);
                invokeAcceleratorAndBlock(16777216);
#endif
#ifdef LLVM_TRACE
                aim_rdmac(in, out);
#else
                mapArrayToAccelerator(
                    16777216,
                    "in",
                    &(in[0]),
                    sizeof(DATA_TYPE) * IN_SIZE * IN_SIZE);
                mapArrayToAccelerator(
                    16777216,
                    "out",
                    &(out[0]),
                    sizeof(DATA_TYPE) * OUT_SIZE * OUT_SIZE);
                invokeAcceleratorAndBlock(16777216);
#endif
            }
        }
    }

    free(in);
    free(out);
}
/* --- GDDR6-AiM accelerator-specific functions end --- */

int main(int tmp, char **argv) {
    /**
     *  Model architecture setup
     */
    /* @tmp: this should be 124M -> 0, 355M -> 1, 775M -> 2, 1558M -> 3 */
    tmp = 0;                            /* model info.: GPT-2 Small */
    i32 epochs = TOTAL_EPOCHS;          /* # of epochs to run */

    /* Compute the layer size from model info. */
    NHEAD = 12 + 4 * tmp + (tmp > 2);   /* # of Multi-head self-attention */
    DIM = NHEAD * 64;                   /* embedding size == layer I/O size */
    NLAYER = 12 * tmp + 12;             /* # of transformer decoder blocks */

    /* Allocate memory space */
    zz = 512;                           /* Max input sequence length */
    memory = malloc(2LL * DIM * DIM * NLAYER * zz);
    void *memory_sp = memory;
    // printf("[DEBUG] Model architecture setup end\n");
    /* --- Model architecture setup end --- */

    /**
     *  Byte Pair Encoding (BPE) load
     */
    bpe = malloc(1e9);

    /* Load the BPE file (vocab.bpe) from the disk */
    fp = fopen("/root/.data/GPT-2/vocab.bpe", "r");

    /* Preprocess the BPE file, since it is not a c-friendly format */
    unsigned char a[tmp = 999], b[tmp];

    for (i32 i = 0; i < VOCAB_SIZE; i++) {
        i32 k = i * tmp;
        if (i < 93) {
            /* The first 92 tokens are just the printable ascii characters */
            bpe[k] = i + 33;
            bpe[k + 1] = 0;
        } else if (i > 254) {
            /* Load tokens above 254 from the BPE file */
            i32 j = 0;
            i32 ret;
            ret = fscanf(fp, "%s %s", a, b);
            ret += 1;
            strcat((char *)a, (char *)b);
            for (i32 i = 0; i < a[i]; i++) {
                /* Handle UTF-8 encoded characters */
                bpe[k + j++] = a[i] ^ 196 ? a[i] : a[++i] - 128;
            }
            bpe[k + j++] = 0;
        } else if (i > 187) {
            /* Tokens above 187 are the nonprintable asii characters (0~32) */
            bpe[k] = i - 188;
            bpe[k + 1] = 0;
        }
    }

    /* Save the user prompt into the history buffer */
    i32 history_tokens[1024];

    /* The initial prompt to make some historical context */
    char *init_seq = \
        "\nAlice: Hello, how are you doing today?" \
        "\nBob: I am doing well. " \
        "I am a language model trained by OpenAI. " \
        "How can I assist you?" \
        "\nAlice: Can you answer my questions?" \
        "\nBob: Yes I will answer your questions. " \
        "What do you want to know?" \
        "\nAlice: What is your name?" \
        "\nBob: My name is Bob." \
        "\nAlice: Nice to meet you Bob. " \
        "I'm alice." \
        "\nBob: How can I help you?";
    num_total_tokens = tokenize(init_seq, history_tokens) - history_tokens;

    i32 last_newline = 0;
    for (i32 i = 0; i < num_total_tokens; i++) {
        if (history_tokens[i] == 18861) {
            last_newline = i + 1;
        }
    }
    last_newline += 1;
    last_newline -= 1;

    // printf("AI");
    // for (i32 i = 0; i < num_total_tokens - last_newline; i++) {
    //     printf("%s", bpe + history_tokens[i + last_newline] * 999);
    // }
    // printf("[DEBUG] Byte Pair Encoding (BPE) load end\n");
    /* --- Byte Pair Encoding (BPE) load end --- */

    /**
     *  Weight loading
     */
    fp = fopen("/root/.data/GPT-2/gpt2-124M.ckpt", "r");

    Matrix weights[999];
    Matrix *out = weights;

    for (i32 i = 0; i < NLAYER; i++) {
        for (i32 j = 0; j < 12; j++) {
            /* Compute the shape of the weights matricies */
            *out++ = read_matrix(DIM + DIM * (j ? (j^8 ? (j^11 ? 0:3):3):2),
                                 DIM * ((j%8 == 3) + 3*(j%8 == 1) + (j == 9)));
        }
    }

    *out++ = read_matrix(DIM, 1);   /* ln_f.bias */
    *out++ = read_matrix(DIM, 1);   /* ln_f.weight */

    Matrix wpe = read_matrix(1024, DIM),
    wte = transpose(read_matrix(VOCAB_SIZE, DIM));
    // printf("[DEBUG] Weight loading end\n");
    /* --- Weight loading end --- */

    /**
     *  I/O
     */
    i32 epoch = 0;
    while (epoch++ < epochs) {
        char buf[1024] = {0};
        i32 T;
        // i32 *ret;

        strcat(buf, "\nAlice: ");
        // printf("\n%s: ", bpe + 20490 * 999);
        fflush(stdout);

#ifdef RAND_PROMPT_LTYPE    /* 100 tokens, 20s on server cpu, 9 inference loops */
        const char *rand_prompt = "Color is the visual perception based on the electromagnetic spectrum. Though color is not an inherent property of matter, color perception is related to an object's emission spectra. For humans, colors are perceived in the visible light spectrum with three types of cells. Animals have a different number of cells or have eyes sensitive to wavelength, such as bees that can distinguish ultraviolet, and thus have a different color sensitivity range. Now, can you tell me what is your favorite color?\n";
        // i32 loops = 9;
        i32 loops = 4;      /* for fast testing */
#endif
#ifdef RAND_PROMPT_STYPE    /* 8 tokens, 5-6s on server cpu, 7 inference loops */
        const char *rand_prompt = "Hi\n";
        i32 loops = 7;
#endif
        memcpy(buf + 8, rand_prompt, strlen(rand_prompt));
        // printf("AI:");

        strcat(buf, "\nBob:");
        num_total_tokens = tokenize(buf, history_tokens + num_total_tokens)   \
                           - history_tokens;

        memory_top = memory;
        tk_done = 0;
        // printf("[DEBUG] Prompt I/O end\n");
        /* --- I/O end --- */

        /**
         *  GPT-2 model inference
         */
        i32 loop = 0;
        while (loop++ < loops) {
            /* Reset the memory location to the top */
            memory = memory_top;

            /*
             *  Compute the context window size as the next largest multiple of
             *  32
             */
            T = num_total_tokens + 32 - num_total_tokens % 32;

            /*
             *  If the number is 0 mod 32, then recompute everything bottom up
             */
            tk_done *= !!(num_total_tokens % 32);

            /* This is the line(vector) to be processed */
            Matrix line = NewMatrix(T, DIM, 1);

            /*
             *  Start by loading the embedding weights and adding the position
             *  encoding
             */
            for (i32 i = 0; i < num_total_tokens; i++) {
                for (i32 j = 0; j < DIM; j++) {
                    line.dat[i * DIM + j] = \
                        wte.dat[history_tokens[i] * DIM + j] \
                        + wpe.dat[j * 1024 + i];
                }
            }
            // printf("[DEBUG] Embedding addition end\n");
            // printf("[DEBUG]\t-> word + positional encoding + token type\n");

            /* Start GPT-2 neural network inference */
            for (i32 i = 0; i < NLAYER; i++) {
                /*
                 *  The layers on the disk are stored by sorting
                 *  alphabetically, because this model weights are converted
                 *  from the original tensorflow model. So we need to convert
                 *  the layer index to the proper offset. (Permute the index)
                 *
                 *  For example, if there are 12 layers:
                 *      disk order: 0 1 10 11 2 3 4 5 6 7 8 9
                 *      permute:    0 1 4 5 6 7 8 9 10 11 2 3   (inverse)
                 */
                i32 permute = 0;
                tmp = 0;
                for (i32 j = 0; j < 10; j++) {
                    if (j == i) {
                        permute = tmp;
                    }
                    tmp++;

                    for (i32 k = 0; k < 10 * (j > 0); k++) {
                        if (j * 10 + k < NLAYER && tmp++ && i == j * 10 + k) {
                            permute = tmp;
                        }
                    }
                }
                // printf("[DEBUG] Permute end\n");

            /* --------------------- GPT-2 core start --------------------- */
                /* Current layer's weights are at this offset */
                layer_weights = weights + 12 * permute;

                /*
                 *  About Linear(): x * W + b
                 *      add_tile(
                 *          matmul_t_fast(a, layer_weights[i + 1])
                 *      , layer_weights[i])
                 */
                /*
                 *  Compute the q, k, v matrix all at once by a big multiply.
                 *  Linear() used here.
                 */
                Matrix t1, t2, qkv;
                t1 = LayerNorm(line, 4);
                aim_linear_gpt2(t1, layer_weights[0 + 1], layer_weights[0], 0);
                t2 = NewMatrix(t1.rows, layer_weights[0 + 1].rows, !tk_done);
                qkv = transpose(slice(t2, 0, T * 3, DIM));
                // printf("[DEBUG] qkv computation end\n");

                /* Make space for the output of the computation */
                Matrix result = NewMatrix(DIM, T, 1);

                /* Multi-head self-attention */
                for (i32 k = 0; k < NHEAD; k++) {
                    /* Split the qkv into each of the heads */
                    Matrix merge = transpose(slice(qkv, k * 3, 64 * T, 3));

                    /*
                     *  Perform the product of the queries and keys and then
                     *  exponentiate
                     */
                    Matrix a = tril(matmul_t_fast(transpose(                  \
                        slice(merge, 0, 64, T)),                              \
                        transpose(slice(merge, T, 64, T))), T);

                    /*
                     *  Finally multiply the softmax output (a/sum(a)) with the
                     *  values matrix
                     */
                    Matrix out = transpose(matmul_t_fast(                     \
                        divide(a, sum(a)), slice(merge, T * 2, 64, T)));

                    /*
                     *  Copy the output to the proper location in the result
                     *  matrix
                     */
                    memcpy(result.dat + 64 * T * k, out.dat, 64 * T * 4);
                }
                // printf("[DEBUG] Multi-head self-attention end\n");

                /* Residual connection. Linear() used here. */
                Matrix t3, t4;
                t3 = transpose(result);
                aim_linear_gpt2(t3, layer_weights[2 + 1], layer_weights[2], 1);
                t4 = NewMatrix(t3.rows, layer_weights[2 + 1].rows, !tk_done);
                line = add(line, t4);
                // printf("[DEBUG] Residual connection end\n");

                /*
                 *  Activation function and residual connection.
                 *  Linear() used here twice.
                 */
                Matrix t5, t6, t7;
                t5 = LayerNorm(line, 6);
                aim_linear_gelu_gpt2(t5, layer_weights[8+1], layer_weights[8]);
                t6 = NewMatrix(t5.rows, layer_weights[8 + 1].rows, !tk_done);
                aim_linear_gpt2(t6, layer_weights[10+1], layer_weights[10], 2);
                t7 = NewMatrix(t6.rows, layer_weights[10 + 1].rows, !tk_done);
                line = add(line, t7);
                // printf("[DEBUG] Feed-forward end\n");
            }

            /* Reset layer weights and do the last layer norm */
            layer_weights = weights;
            line = LayerNorm(line, 12 * NLAYER);

            /* And finally compute the output logits */
            tk_done = 0;
            i32 tmp = num_total_tokens;
            num_total_tokens = 1;

            /* Output token probabilities (logits) */
            aim_linear_gpt2(line, wte, wte, 3);
            Matrix result = NewMatrix(VOCAB_SIZE, 1, 1);
            // printf("[DEBUG] BERT_base core end end\n");
            /* ---------------------- GPT-2 core end ---------------------- */

            tk_done = num_total_tokens = tmp;

            /* Get the argmax token */
            tmp = 0;
            for (i32 i = 0; i < VOCAB_SIZE; i++) {
                if (result.dat[i] > result.dat[tmp]) {
                    tmp = i;
                }
            }

            /* If the history is too long, then purge by half */
            if (num_total_tokens == zz) {
                memcpy(history_tokens, history_tokens + zz / 2, tmp * 2);
                num_total_tokens -= zz / 2;
                tk_done = 0;
            }

            /* Write it to the history buffer */
            history_tokens[num_total_tokens++] = tmp;
            // printf("[DEBUG] BERT_base model inference end\n");
            /* --- GPT-2 model inference end --- */

            /**
             *  I/O
             */
            /* If it's a newline this is the end of the converstaion */
            if (bpe[tmp * 999] == 10) {
                break;
            }

            /* Otherwise print it and keep generating along */
            // printf("%s", bpe + tmp * 999);
            fflush(stdout);
            /* --- I/O end --- */
        }
    }
    // printf("[DEBUG] Program end\n");

    fclose(fp);
    // printf("[DEBUG] Release fp\n");
    free(memory_sp);
    // printf("[DEBUG] Release memory\n");
    free(bpe);
    // printf("[DEBUG] Release bpe\n");

    return (EXIT_SUCCESS);
}