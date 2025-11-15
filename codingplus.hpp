#pragma once
#include <stdint.h>
#include <vector>
#include <memory>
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

fn panic() -> void {
    throw Panic();
}
fn panic(String msg) -> void {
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
fn pair_first(std::pair<T1, T2> a) {
    return a.first;
}
template<typename T1, typename T2>
fn pair_second(std::pair<T1, T2> a) {
    return a.second;
}

