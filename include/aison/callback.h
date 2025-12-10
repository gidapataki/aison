#pragma once
#include <utility>

namespace aison::detail {

template<typename R, typename... Args>
class SmallCallback
{
public:
    SmallCallback() = default;

    SmallCallback(SmallCallback&& other) noexcept { moveFrom(std::move(other)); }
    SmallCallback& operator=(SmallCallback&& other) noexcept
    {
        if (this != &other) {
            reset();
            moveFrom(std::move(other));
        }
        return *this;
    }

    SmallCallback(const SmallCallback& other) { copyFrom(other); }
    SmallCallback& operator=(const SmallCallback& other)
    {
        if (this != &other) {
            reset();
            copyFrom(other);
        }
        return *this;
    }

    ~SmallCallback() { reset(); }

    template<typename F>
    explicit SmallCallback(F&& fn)
    {
        emplace(std::forward<F>(fn));
    }

    template<typename F>
    SmallCallback& operator=(F&& fn)
    {
        emplace(std::forward<F>(fn));
        return *this;
    }

    template<typename F>
    void emplace(F&& fn)
    {
        reset();
        using Fn = std::decay_t<F>;
        ctx_ = new Fn(std::forward<F>(fn));
        call_ = [](void* ctx, Args... args) -> R {
            return (*static_cast<Fn*>(ctx))(std::forward<Args>(args)...);
        };
        destroy_ = [](void* ctx) { delete static_cast<Fn*>(ctx); };
        clone_ = [](void* ctx) -> void* { return new Fn(*static_cast<Fn*>(ctx)); };
    }

    explicit operator bool() const { return call_ != nullptr; }

    R operator()(Args... args) const
    {
        if constexpr (std::is_void_v<R>) {
            if (call_) {
                call_(ctx_, std::forward<Args>(args)...);
            }
        } else {
            if (call_) {
                return call_(ctx_, std::forward<Args>(args)...);
            }
            return R{};
        }
    }

private:
    void reset()
    {
        if (destroy_) {
            destroy_(ctx_);
        }
        ctx_ = nullptr;
        call_ = nullptr;
        destroy_ = nullptr;
        clone_ = nullptr;
    }

    void copyFrom(const SmallCallback& other)
    {
        call_ = other.call_;
        destroy_ = other.destroy_;
        clone_ = other.clone_;
        if (other.ctx_ && clone_) {
            ctx_ = clone_(other.ctx_);
        }
    }

    void moveFrom(SmallCallback&& other)
    {
        ctx_ = other.ctx_;
        call_ = other.call_;
        destroy_ = other.destroy_;
        clone_ = other.clone_;
        other.ctx_ = nullptr;
        other.call_ = nullptr;
        other.destroy_ = nullptr;
        other.clone_ = nullptr;
    }

    void* ctx_ = nullptr;
    R (*call_)(void*, Args...) = nullptr;
    void (*destroy_)(void*) = nullptr;
    void* (*clone_)(void*) = nullptr;
};

}  // namespace aison::detail
