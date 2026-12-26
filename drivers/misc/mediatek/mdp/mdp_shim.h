#ifndef MDP_SHIM_H
#define MDP_SHIM_H
struct cmdq_command_buffer { void *va_base; unsigned int cmd_buf_size; unsigned int avail_buf_size; };
#define CMDQ_CLT_MDP 1
#endif
