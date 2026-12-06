#include "SplitPrg.h"

#include <algorithm>
#include <exception>
#include <queue>
#include <stdexcept>
#include <thread>
#include <utility>

namespace {

struct ScheduledCoroutine {
	std::chrono::steady_clock::time_point wakeTime;
	CoroutineTask::Handle coroutine;
};

struct LaterWake {
	bool operator()(const ScheduledCoroutine &left, const ScheduledCoroutine &right) const noexcept {
		return left.wakeTime > right.wakeTime;
	}
};

std::priority_queue<ScheduledCoroutine, std::vector<ScheduledCoroutine>, LaterWake> scheduledCoroutines;
std::queue<unsigned char> digits;

void resume(CoroutineTask::Handle coroutine) {
	coroutine.resume();
	if (coroutine.promise().exception) {
		std::rethrow_exception(coroutine.promise().exception);
	}
}

}

CoroutineTask CoroutineTask::promise_type::get_return_object() {
	return CoroutineTask{Handle::from_promise(*this)};
}

CoroutineTask::CoroutineTask(Handle handle) noexcept : handle_(handle) {}

CoroutineTask::CoroutineTask(CoroutineTask &&other) noexcept
	: handle_(std::exchange(other.handle_, {})) {}

CoroutineTask::~CoroutineTask() {
	if (handle_) {
		handle_.destroy();
	}
}

void SleepAwaitable::await_suspend(CoroutineTask::Handle coroutine) const {
	scheduledCoroutines.push({std::chrono::steady_clock::now() + duration, coroutine});
}

SleepAwaitable sleepFor(std::chrono::milliseconds duration) {
	return {duration};
}

void runCoroutines(CoroutineTask first, CoroutineTask second) {
	scheduledCoroutines = {};
	std::vector<CoroutineTask> coroutines;
	coroutines.push_back(std::move(first));
	coroutines.push_back(std::move(second));

	try {
		for (const auto &coroutine : coroutines) {
			resume(coroutine.handle());
		}

		while (!std::all_of(coroutines.begin(), coroutines.end(), [](const CoroutineTask &coroutine) {
			return coroutine.handle().done();
		})) {
			if (scheduledCoroutines.empty()) {
				throw std::logic_error("A coroutine suspended without a scheduled wake-up");
			}

			std::this_thread::sleep_until(scheduledCoroutines.top().wakeTime);
			const auto now = std::chrono::steady_clock::now();
			while (!scheduledCoroutines.empty() && scheduledCoroutines.top().wakeTime <= now) {
				const auto coroutine = scheduledCoroutines.top().coroutine;
				scheduledCoroutines.pop();
				if (!coroutine.done()) {
					resume(coroutine);
				}
			}
		}
	} catch (...) {
		scheduledCoroutines = {};
		throw;
	}
}

std::size_t readDigits(unsigned char *buffer, std::size_t len) {
	std::size_t read = 0;
	while (read < len && !digits.empty()) {
		buffer[read++] = digits.front();
		digits.pop();
	}
	return read;
}

std::size_t writeDigits(const unsigned char *buffer, std::size_t len) {
	for (std::size_t i = 0; i < len; ++i) {
		digits.push(buffer[i]);
	}
	return len;
}
