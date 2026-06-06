#include "global.h"
#include "ycsb.h"
#include "tpcc.h"
#include "test.h"
#include "thread.h"
#include "manager.h"
#include "mem_alloc.h"
#include "query.h"
#include "plock.h"
#include "occ.h"
#include "vll.h"
#include "worker.h"

void f(uint64_t tid);

thread_t ** m_thds;

// defined in parser.cpp
void parser(int argc, char * argv[]);

int main(int argc, char* argv[])
{
	printf("Taras fibers 2!\n");
	parser(argc, argv);

	construct_round_robin_workers(g_worker_cnt);
	
	mem_allocator.init(g_part_cnt, MEM_SIZE / g_part_cnt); 
	stats.init();
	glob_manager = (Manager *) _mm_malloc(sizeof(Manager), 64);
	glob_manager->init();
	if (g_cc_alg == DL_DETECT) 
		dl_detector.init();
	printf("mem_allocator initialized!\n");
	workload * m_wl;
	switch (WORKLOAD) {
		case YCSB :
			m_wl = new ycsb_wl; break;
		case TPCC :
			m_wl = new tpcc_wl; break;
		case TEST :
			m_wl = new TestWorkload; 
			((TestWorkload *)m_wl)->tick();
			break;
		default:
			assert(false);
	}
	m_wl->init();
	printf("workload initialized!\n");
	
	uint64_t thd_cnt = g_thread_cnt;
	std::vector<boost::fibers::fiber> m_fibers;
	m_thds = new thread_t * [thd_cnt];
	for (uint32_t i = 0; i < thd_cnt; i++)
		m_thds[i] = (thread_t *) _mm_malloc(sizeof(thread_t), 64);
	// query_queue should be the last one to be initialized!!!
	// because it collects txn latency
	query_queue = (Query_queue *) _mm_malloc(sizeof(Query_queue), 64);
	if (WORKLOAD != TEST)
		query_queue->init(m_wl);
	warmup_bar.emplace(g_thread_cnt);
	printf("query_queue initialized!\n");
#if CC_ALG == HSTORE
	part_lock_man.init();
#elif CC_ALG == OCC
	occ_man.init();
#elif CC_ALG == VLL
	vll_man.init();
#endif

	for (uint32_t i = 0; i < thd_cnt; i++) 
		m_thds[i]->init(i, m_wl);

	if (WARMUP > 0){
		// boost::fibers::fiber
		// printf("WARMUP start!\n");
		// for (uint32_t i = 0; i < thd_cnt - 1; i++) {
		// 	uint64_t vid = i;
		// 	pthread_create(&p_thds[i], NULL, f, (void *)vid);
		// }
		// f((void *)(thd_cnt - 1));
		// for (uint32_t i = 0; i < thd_cnt - 1; i++)
		// 	pthread_join(p_thds[i], NULL);
		// printf("WARMUP finished!\n");
	}
	warmup_finish = true;
// 	pthread_barrier_init( &warmup_bar, NULL, g_thread_cnt );
// #ifndef NOGRAPHITE
// 	CarbonBarrierInit(&enable_barrier, g_thread_cnt);
// #endif
// 	pthread_barrier_init( &warmup_bar, NULL, g_thread_cnt );

	// spawn and run txns again.
	int64_t starttime = get_server_clock();
	for (uint32_t i = 0; i < thd_cnt - 1; i++) {
		uint64_t vid = i;
		m_fibers.emplace_back(std::allocator_arg, boost::context::protected_fixedsize_stack(8 * 1024 * 1024), f, vid);
	}
	f(thd_cnt - 1);
	for (uint32_t i = 0; i < thd_cnt - 1; i++) 		m_fibers[i].join();
	int64_t endtime = get_server_clock();
	
	if (WORKLOAD != TEST) {
		printf("PASS! SimTime = %ld\n", endtime - starttime);
		if (STATS_ENABLE)
			stats.print();
	} else {
		((TestWorkload *)m_wl)->summarize();
	}
	
	destruct_workers();
	return 0;
}

void f(uint64_t tid) {
	m_thds[tid]->run();
}
