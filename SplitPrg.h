/*
 * SplitPrg.h
 *
 *  Created on: 08.11.2016
 *      Author: lechu
 */

#ifndef SPLITPRG_H_
#define SPLITPRG_H_

#include <chrono>
#include <cstddef>
#include <coroutine>
#include <exception>
#include <vector>

class CoroutineTask {
public:
	struct promise_type {
		std::exception_ptr exception;

		CoroutineTask get_return_object();
		std::suspend_always initial_suspend() const noexcept { return {}; }
		std::suspend_always final_suspend() const noexcept { return {}; }
		void return_void() const noexcept {}
		void unhandled_exception() noexcept { exception = std::current_exception(); }
	};

	using Handle = std::coroutine_handle<promise_type>;

	explicit CoroutineTask(Handle handle) noexcept;
	CoroutineTask(const CoroutineTask &) = delete;
	CoroutineTask &operator=(const CoroutineTask &) = delete;
	CoroutineTask(CoroutineTask &&other) noexcept;
	~CoroutineTask();

	Handle handle() const noexcept { return handle_; }

private:
	Handle handle_;
};

struct SleepAwaitable {
	std::chrono::milliseconds duration;

	bool await_ready() const noexcept { return duration <= std::chrono::milliseconds::zero(); }
	void await_suspend(CoroutineTask::Handle coroutine) const;
	void await_resume() const noexcept {}
};

SleepAwaitable sleepFor(std::chrono::milliseconds duration);
void runCoroutines(CoroutineTask first, CoroutineTask second);
std::size_t writeDigits(const unsigned char *buffer, std::size_t len);
std::size_t readDigits(unsigned char *buffer, std::size_t len);

#endif /* SPLITPRG_H_ */
