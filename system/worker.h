#pragma once 

#include "global.h"

void construct_round_robin_workers(size_t workers_cnt);

void construct_work_stealing_workers(size_t workers_cnt);

void destruct_workers();