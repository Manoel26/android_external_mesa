/*
 * Copyright © 2026 hiru
 * SPDX-License-Identifier: MIT
 */

#ifndef FD3_NIR_H_
#define FD3_NIR_H_

#include <stdbool.h>
#include <stdint.h>

#include "util/macros.h"

struct nir_shader;

/* dwords of a storage buffer in the constants: its address and its size */
#define FD3_SSBO_DW 2
/* the storage buffers of a stage */
#define FD3_MAX_SSBOS 8

/* The shared memory of a workgroup in the hardware */
#define FD3_LOCAL_MEM_SIZE 8192
/* What a shader may have: past that of the hardware it is in a buffer, of
 * FD3_BIG_SHARED_SLOTS workgroups (a power of two), whose address and size
 * are in the table of the storage buffers after them
 */
#define FD3_MAX_SHARED_SIZE 16384
#define FD3_BIG_SHARED_SLOTS 256
#define FD3_BIG_SHARED_ENTRY FD3_MAX_SSBOS

/* Then the storage images, which are linear: the address, the bytes from a
 * row and from a slice to the next, and the size in texels, the layers as
 * the depth
 */
#define FD3_MAX_IMAGES 4
#define FD3_IMAGE_DW 8
#define FD3_IMAGE_BASE_DW ALIGN_POT((FD3_BIG_SHARED_ENTRY + 1) * FD3_SSBO_DW, 4)
enum {
   FD3_IMAGE_IOVA,
   FD3_IMAGE_PITCH,
   FD3_IMAGE_SLICE,
   FD3_IMAGE_WIDTH = 4,
   FD3_IMAGE_HEIGHT,
   FD3_IMAGE_DEPTH,
};

/* Then the sizes of the textures with samples, the height in the upper half */
#define FD3_MAX_MS_SIZES 16
#define FD3_MS_SIZE_BASE_DW (FD3_IMAGE_BASE_DW + FD3_MAX_IMAGES * FD3_IMAGE_DW)

bool fd3_nir_lower_centroid(struct nir_shader *nir);
bool fd3_nir_needs_ms_size(struct nir_shader *nir);
bool fd3_nir_lower_tex_ms(struct nir_shader *nir, uint32_t table_vec4);
bool fd3_nir_lower_images(struct nir_shader *nir, uint32_t table_vec4);
bool fd3_nir_needs_big_shared(struct nir_shader *nir);
bool fd3_nir_lower_big_shared(struct nir_shader *nir, uint32_t table_vec4);
bool fd3_nir_lower_ssbos(struct nir_shader *nir, uint32_t table_vec4);
bool fd3_nir_fold_workgroup(struct nir_shader *nir);
bool fd3_nir_lower_gather(struct nir_shader *nir);
bool fd3_nir_has_shared_atomics(struct nir_shader *nir);

#endif /* FD3_NIR_H_ */
