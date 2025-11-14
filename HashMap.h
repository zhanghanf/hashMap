#pragma once
#include<iostream>
using std::cout;

// 状态枚举（修正拼写）
enum State {
    STATE_UNUSED,  // 从未使用
    STATE_USING,   // 正在使用
    STATE_DEL,     // 元素被删
};

struct Bucket {
    int key;
    State state;
    Bucket(int key = 0, State state = STATE_UNUSED) :
        key(key), state(state) {
    }
};

class HashMap {
private:
    Bucket* table_;
    int tableSize;     // 哈希表长度
    int usedBucketNum; // 已使用桶的个数（修正变量名）
    double loadFactor; // 装载因子
    static int Primes_[10]; // 扩容素数表
    int primeIdx;     // 当前使用的素数索引

    // 扩容函数
    void expand() {
        ++primeIdx;
        if (primeIdx >= 10) {
            throw "Hash table too large";
        }

        int newSize = Primes_[primeIdx];
        Bucket* newTable = new Bucket[newSize];

        // 迁移数据（使用新表大小）
        for (int i = 0; i < tableSize; i++) {
            if (table_[i].state == STATE_USING) {
                int idx = table_[i].key % newSize;

                while (newTable[idx].state == STATE_USING) {
                    idx = (idx + 1) % newSize;
                }

                newTable[idx] = table_[i];
            }
        }

        // 更新成员变量
        delete[] table_;
        table_ = newTable;
        tableSize = newSize;
    }

public:
    HashMap(int size = 3, double lf = 0.75) :
        usedBucketNum(0), loadFactor(lf), primeIdx(0)
    {
        // 寻找合适的初始大小
        for (; primeIdx < 10; primeIdx++) {
            if (Primes_[primeIdx] >= size) break;
        }
        if (primeIdx == 10) primeIdx = 9;

        tableSize = Primes_[primeIdx];
        table_ = new Bucket[tableSize];
    }

    bool insert(int key) {
        // 检查装载因子
        if (usedBucketNum * 1.0 / tableSize > loadFactor) {
            expand();
        }

        int idx = key % tableSize;
        int i = idx;

        do {
            // 找到可用位置（修正变量使用）
            if (table_[i].state != STATE_USING) {
                table_[i].key = key;
                table_[i].state = STATE_USING;
                usedBucketNum++;
                return true;
            }
            i = (i + 1) % tableSize;
        } while (i != idx);

        return false;
    }

    bool erase(int key) {
        int idx = key % tableSize;
        int i = idx;

        do {
            if (table_[i].state == STATE_USING &&
                table_[i].key == key)
            {
                table_[i].state = STATE_DEL;
                usedBucketNum--;
                return true;
            }
            i = (i + 1) % tableSize;
        } while (i != idx);

        return false;
    }

    bool find(int key) {
        int idx = key % tableSize;
        int i = idx;

        do {
            if (table_[i].state == STATE_USING &&
                table_[i].key == key)
            {
                return true;
            }
            i = (i + 1) % tableSize;
        } while (i != idx);

        return false;
    }

    ~HashMap() {
        delete[] table_;
    }
};

// 静态成员初始化（修正语法）
int HashMap::Primes_[10] = { 3,7,23,27,97,251,443,911,1471,42337 };

