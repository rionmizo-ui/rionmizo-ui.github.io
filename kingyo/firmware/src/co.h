// co.h — main.js の「ジェネレータで書いた演出」を C++20 のコルーチンで書くための小さな道具
//   JS: yield 0.5          → co_yield 0.5;               （0.5 秒待つ）
//   JS: yield () => cond   → co_yield Until([&]{...});   （cond が true になるまで毎フレーム確かめる）
//   JS: yield* sub()       → co_yield sub();             （別の演出を最後まで流す。int r = co_yield sub(); で戻り値）
//   JS: return x           → co_return x;                （戻り値は int。0=ふつう）
#pragma once
#include "real.h"
#include <coroutine>
#include <functional>
#include <utility>

namespace kingyo {

struct Until { std::function<bool()> f; template <class F> explicit Until(F&& g) : f(std::forward<F>(g)) {} };

class Co {
 public:
  struct promise_type;
  using H = std::coroutine_handle<promise_type>;
  struct promise_type {
    int kind = 0;               // 0=なし 1=待つ 2=条件 3=子
    real wait = 0;
    std::function<bool()> cond;
    H child = nullptr;
    int ret = 0, ret_child = 0;
    struct ChildAw { promise_type* p; bool await_ready() noexcept { return false; } void await_suspend(H) noexcept {} int await_resume() noexcept { return p->ret_child; } };
    Co get_return_object() { return Co(H::from_promise(*this)); }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    std::suspend_always yield_value(real w) { kind = 1; wait = w; return {}; }
    std::suspend_always yield_value(int w) { kind = 1; wait = w; return {}; }
    std::suspend_always yield_value(Until u) { kind = 2; cond = std::move(u.f); return {}; }
    ChildAw yield_value(Co&& c) { kind = 3; child = c.h_; c.h_ = nullptr; return ChildAw{this}; }
    void return_value(int v) { ret = v; }
    void unhandled_exception() {}
  };
  Co() = default;
  explicit Co(H h) : h_(h) {}
  Co(Co&& o) noexcept : h_(o.h_) { o.h_ = nullptr; }
  Co& operator=(Co&& o) noexcept { if (this != &o) { reset(); h_ = o.h_; o.h_ = nullptr; } return *this; }
  Co(const Co&) = delete;
  ~Co() { reset(); }
  void reset() { if (h_) { destroyTree(h_); h_ = nullptr; } }
  bool valid() const { return h_ != nullptr; }
  bool done() const { return !h_ || h_.done(); }
  int result() const { return h_ ? h_.promise().ret : 0; }

  // JS の it.next() にあたる。戻り：done か、待ち（数）か、条件か
  struct Step { bool done; int kind; real wait; std::function<bool()>* cond; int ret; };
  Step next() { return step(h_); }

 private:
  H h_ = nullptr;
  static void destroyTree(H h) { if (h.promise().child) destroyTree(h.promise().child); h.destroy(); }
  static Step step(H h) {
    auto& p = h.promise();
    for (;;) {
      if (p.child) {
        Step s = step(p.child);
        if (!s.done) return s;
        int r = s.ret; p.child.destroy(); p.child = nullptr; p.ret_child = r;
      }
      p.kind = 0; h.resume();
      if (h.done()) return {true, 0, 0, nullptr, p.ret};
      if (p.kind == 3) continue;   // 子へ入る
      if (p.kind == 1) return {false, 1, p.wait, nullptr, 0};
      if (p.kind == 2) return {false, 2, 0, &p.cond, 0};
      return {false, 0, 0, nullptr, 0};
    }
  }
};

}  // namespace kingyo
