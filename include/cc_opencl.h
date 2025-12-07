#pragma once

#ifdef __cplusplus
extern "C" {
#endif

int initialize_gpu(int gpu_index);
int finish_gpu(int gpu_index);
void shutdown_gpu(int gpu_index);
int execute_pairwise_similarity_gpu(int gpu_index, void* states_nd, void* output_similarity_nn,
                                   int N, int D);
const char* cc_get_last_error(void);

#ifdef __cplusplus
}
#endif

