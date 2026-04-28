#pragma once

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

void ntp_time_init(void);
bool ntp_time_is_synced(void);
bool ntp_time_get_str(char *buf, size_t buf_size);

#ifdef __cplusplus
}
#endif
