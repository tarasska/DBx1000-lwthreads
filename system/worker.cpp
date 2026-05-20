#include "worker.h"

void print_worker_thread() {
    std::ostringstream buffer;
    buffer << "thread started " << std::this_thread::get_id() << std::endl;
    std::cout << buffer.str() << std::flush;    
}

void await_termintation() {
    std::unique_lock<std::mutex> lk(g_worker_mutex);
    g_worker_terminate_cv.wait(lk, [](){ return !g_keep_alive_workers; });
}

void init_round_robin_thread() {
    print_worker_thread();
    boost::fibers::use_scheduling_algorithm<boost::fibers::algo::round_robin>();
    await_termintation();   
}

void init_work_stealing_thread(std::uint32_t thread_cnt, std::uint32_t cpu_id) {
    print_worker_thread();
    boost::fibers::use_scheduling_algorithm<boost::fibers::algo::work_stealing>(thread_cnt);
    await_termintation();
}

void construct_round_robin_workers(size_t workers_cnt) {
    std::cout << "ROUND ROBIN SCHED WITH WORKERS=" << workers_cnt << std::endl;

    for (size_t i = 1; i < workers_cnt; ++i) {
        g_workers.emplace_back(init_round_robin_thread);
    }
    boost::fibers::use_scheduling_algorithm<boost::fibers::algo::round_robin>();
}

void construct_work_stealing_workers(size_t workers_cnt) {
    std::cout << "WORK STEALING SCHED WITH WORKERS=" << workers_cnt << std::endl;
    for (size_t i = 1; i < workers_cnt; ++i) {
        g_workers.emplace_back(init_work_stealing_thread, workers_cnt, i);
    }
    boost::fibers::use_scheduling_algorithm<boost::fibers::algo::work_stealing>(workers_cnt);
}

void destruct_workers() {
    g_keep_alive_workers = false;
    g_worker_terminate_cv.notify_all();
    for (auto& t : g_workers) {
        t.join();
    }
}