#pragma once
/* Developer Tools links the chat overlay into xbox_input. Standalone input,
   settings, prompt and diagnostics tests have no online session. */
#include "../../src/network/pc_online_chat.h"
int pc_online_chat_read(PcChatState *out) {(void)out;return 0;}
int pc_online_chat_send(uint32_t session,unsigned channel,const char *text) {(void)session;(void)channel;(void)text;return 0;}
