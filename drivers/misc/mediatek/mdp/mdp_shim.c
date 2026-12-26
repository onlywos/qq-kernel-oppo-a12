#include <linux/types.h>
#include <linux/fs.h>
#include "mdp_cmdq_record.h"
#include "mdp_cmdq_helper_ext.h"
s32 cmdq_op_write_reg(struct cmdqRecStruct*,u32,CMDQ_VARIABLE,u32);
s32 cmdq_op_poll(struct cmdqRecStruct*,u32,u32,u32);
s32 cmdq_op_wait(struct cmdqRecStruct*,enum cmdq_event);
s32 cmdq_op_wait_no_clear(struct cmdqRecStruct*,enum cmdq_event);
s32 cmdq_op_clear_event(struct cmdqRecStruct*,enum cmdq_event);
s32 cmdq_op_set_event(struct cmdqRecStruct*,enum cmdq_event);
s32 cmdq_op_read_reg_to_mem(struct cmdqRecStruct*,cmdqBackupSlotHandle,u32,u32);
s32 cmdq_op_write_from_data_register(struct cmdqRecStruct*,enum cmdq_gpr_reg,u32);
s32 cmdq_op_write_reg_ex(struct cmdqRecStruct*h,struct cmdq_command_buffer*b,u32 a,CMDQ_VARIABLE v,u32 m){return cmdq_op_write_reg(h,a,v,m);}
s32 cmdq_op_poll_ex(struct cmdqRecStruct*h,struct cmdq_command_buffer*b,u32 a,CMDQ_VARIABLE v,u32 m){return cmdq_op_poll(h,a,v,m);}
s32 cmdq_op_wait_ex(struct cmdqRecStruct*h,struct cmdq_command_buffer*b,enum cmdq_event e){return cmdq_op_wait(h,e);}
s32 cmdq_op_wait_no_clear_ex(struct cmdqRecStruct*h,struct cmdq_command_buffer*b,enum cmdq_event e){return cmdq_op_wait_no_clear(h,e);}
s32 cmdq_op_clear_event_ex(struct cmdqRecStruct*h,struct cmdq_command_buffer*b,enum cmdq_event e){return cmdq_op_clear_event(h,e);}
s32 cmdq_op_set_event_ex(struct cmdqRecStruct*h,struct cmdq_command_buffer*b,enum cmdq_event e){return cmdq_op_set_event(h,e);}
s32 cmdq_op_read_reg_to_mem_ex(struct cmdqRecStruct*h,struct cmdq_command_buffer*b,cmdqBackupSlotHandle s,u32 i,u32 a){return cmdq_op_read_reg_to_mem(h,s,i,a);}
s32 cmdq_op_write_from_reg_ex(struct cmdqRecStruct*h,struct cmdq_command_buffer*b,u32 w,u32 f){return cmdq_op_write_from_data_register(h,f,w);}
s32 cmdq_op_acquire_ex(struct cmdqRecStruct*h,struct cmdq_command_buffer*b,enum cmdq_event e){return 0;}
s32 cmdq_alloc_write_addr(u32 c,dma_addr_t*p,u32 cl,void*f){return cmdqCoreAllocWriteAddress(c,p,cl,f);}
s32 cmdq_free_write_addr(dma_addr_t p,u32 cl){return cmdqCoreFreeWriteAddress(p,cl);}
s32 cmdq_free_write_addr_by_node(u32 c,void*f){return 0;}
s32 cmdq_pkt_copy_cmd(struct cmdqRecStruct*,void*,u32,bool);
s32 cmdq_handle_flush_cmd_buf(struct cmdqRecStruct*h,struct cmdq_command_buffer*b){if(cmdq_pkt_copy_cmd(h,b->va_base,4096-b->avail_buf_size,false))return -14;b->avail_buf_size=4096;return 0;}
bool cmdq_core_check_user_valid(void*s,u32 z){return true;}
void cmdq_core_dump_active(void){}
void cmdq_core_ftrace(void){}
void *cmdq_pkt_get_curr_buf_pa(void){return 0;}
void cmdq_pkt_move(void){}
void cmdq_pkt_perf_end(void){}
void cmdq_pkt_store(void){}
void *mdp_mmp_get_event(void){return 0;}
bool cmdq_core_ftrace2_enabled(void){return false;}
void cmdq_pkt_store64_value_reg(void){}
s32 cmdq_mdp_handle_create(struct cmdqRecStruct**h){s32 r=cmdq_task_create(CMDQ_SCENARIO_USER_MDP,h);if(!r&&*h){int i;for(i=0;i<8;i++)(*h)->slot_ids[i]=-1;}return r;}
s32 cmdq_pkt_finalize(struct cmdq_pkt*);
s32 cmdq_mdp_handle_flush(struct cmdqRecStruct*h){h->finalized=true;cmdq_pkt_finalize(h->pkt);cmdq_mdp_flush_async_impl(h);return 0;}
s32 cmdq_mdp_handle_sec_setup(void*s,struct cmdqRecStruct*h){return 0;}
void cmdq_mdp_meta_replace_sec_addr(void*m,void*u,struct cmdqRecStruct*h){}
s32 cmdq_mdp_op_readback(struct cmdqRecStruct*h,void*b,u32 a,u32 i){return -1;}
static u32 mdp_bases[]={0x14000000,0x14004000,0x14005000,0x14006000,0x14007000,0x14008000,0x14009000,0x1400a000,0x1400f000,0x14001000,0x15000000,0x15004000,0x15007000,0x15020000,0x15022000};
u32 cmdq_mdp_get_hw_reg(int b,u16 o){if(b<0||b>=15||o>0x1000)return 0;return mdp_bases[b]+(o&~3);}
u32 cmdq_mdp_get_hw_port(int b){return 0;}
u32 cmdq_mdp_handle_get_instr_count(struct cmdqRecStruct*h){return 0;}
void cmdq_mdp_update_sec_addr_index(void){}
int cmdqCoreFreeWriteAddressByNode(void*f,enum CMDQ_CLT_ENUM c){return 0;}
bool cmdq_core_profile_pqreadback_enabled(void){return false;}
bool cmdq_core_profile_pqreadback_once_enabled(void){return false;}
void cmdq_driver_dump_readback(u32*a,u32 c,u32*v){}
s32 cmdq_driver_ioctl_query_usage(void*f,unsigned long p){return -1;}
s32 cmdq_driver_ioctl_query_cap_bits(unsigned long p){return -1;}
s32 cmdq_driver_ioctl_query_dts(unsigned long p){return -1;}
s32 cmdq_driver_ioctl_notify_engine(unsigned long p){return -1;}
#include <linux/init.h>
void mdp_ion_create(const char*);
static int __init mdp_shim_init(void){mdp_ion_create("MDP");return 0;}
late_initcall(mdp_shim_init);

