#pragma once
#include <exception>
#include <iostream>
#include <stdexcept>
#include <stdint.h>
#include <string>
#include <utility>

typedef int8_t    i8;
typedef int16_t   i16;
typedef int32_t   i32;
typedef int64_t   i64;
typedef uint8_t   u8;
typedef uint16_t  u16;
typedef uint32_t  u32;
typedef uint64_t  u64;

using String  = std::string;
using WString = std::wstring;

#define fn      auto
#define let     const auto
#define mut     auto
#define type    using

struct TemplateErr {
public:
    TemplateErr() {
        msg = "";
    }
    TemplateErr(String msg1) {
        msg = msg1;
    }
    String what() {
        return msg;
    }
protected:
    String msg;
};
struct Panic: public TemplateErr {
public:
    Panic() : TemplateErr() {}
    Panic(String msg) : TemplateErr(msg) {}
};

static fn panic() -> void {
    throw Panic();
}
static fn panic(String msg) -> void {
    throw Panic(msg);
}

template<typename T>
struct Option {
public:
    using unwrapor_t = std::pair<T, i8>;
    Option() {
        state = State::None;
    }
    Option(T val) {
        state = State::Some;
        value = val;
    }
    bool is_some() {
        return state == State::Some;
    }
    bool is_none() {
        return state == State::None;
    }
    T unwrap() {
        if(state == State::Some) {
            return value;
        } else {
            panic("对None的Option对象调用unwrap");
        }
    }
    unwrapor_t unwrap_or(T default_) {
        if(state == State::Some) {
            return std::make_pair(value,     static_cast<i8>(1));
        } else {
            return std::make_pair(default_,  static_cast<i8>(0));
        }
    }
protected:
    enum class State {
        Some,
        None,
    } state;
    T value;
};

typedef Option<i8>      i8Option;
typedef Option<i16>     i16Option;
typedef Option<i32>     i32Option;
typedef Option<i64>     i64Option;
typedef Option<u8>      u8Option;
typedef Option<u16>     u16Option;
typedef Option<u32>     u32Option;
typedef Option<u64>     u64Option;

template<typename T1, typename T2>
static fn pair_first(std::pair<T1, T2> a) {
    return a.first;
}
template<typename T1, typename T2>
static fn pair_second(std::pair<T1, T2> a) {
    return a.second;
}
template<typename T1, typename T2>
static fn mkpair(T1 a, T2 b) -> std::pair<T1, T2> {
    return std::make_pair(a, b);
}

template<typename T, typename E>
struct Result {
public:
    using unwrapor_t    = std::pair<T, i8>;
    using unwraperror_t = std::pair<E, i8>;
    Result(T ok_val) {
        okval = ok_val;
        state = State::Ok;
    }
    Result(E err_val) {
        errval = err_val;
        state = State::Err;
    }
    bool is_ok() {
        return state == State::Ok;
    }
    bool is_err() {
        return state == State::Err;
    }
    T unwrap() {
        if(state == State::Ok) {
            return okval;
        } else {
            panic("对状态Err的Result调用unwrap()");
        }
    }
    E unwrap_err() {
        if(state == State::Err) {
            return errval;
        } else {
            panic("对状态Ok的Result调用unwrap_err()");
        }
    }
    unwrapor_t unwrap_or(T default_) {
        if(state == State::Ok) {
            return std::make_pair(okval,    static_cast<i8>(1));
        } else {
            return std::make_pair(default_, static_cast<i8>(0));
        }
    }
    unwraperror_t unwrap_err_or(E default_) {
        if(state == State::Err) {
            return std::make_pair(errval,   static_cast<i8>(1));
        } else {
            return std::make_pair(default_, static_cast<i8>(0));
        }
    }
protected:
    enum class State {
        Ok,
        Err,
    } state;
    T okval;
    E errval;
};

typedef Result<i8,  String>    i8Result;
typedef Result<i16, String>    i16Result;
typedef Result<i32, String>    i32Result;
typedef Result<i64, String>    i64Result;
typedef Result<u8,  String>    u8Result;
typedef Result<u16, String>    u16Result;
typedef Result<u32, String>    u32Result;
typedef Result<u64, String>    u64Result;

struct RuntimeErr: public TemplateErr {
public:
    RuntimeErr():TemplateErr() {}
    RuntimeErr(String msg): TemplateErr(msg) {}
};

#define TRY           try
#define RUNTIME_ERR   catch(RuntimeErr& e)
#define PANIC         catch(Panic& e)
#define PANIC_DIE     \
    catch(Panic& err) { \
        std::cout << "程序Panic错误! 错误信息: " << err.what() << std::endl; \
        std::terminate(); \
    }

