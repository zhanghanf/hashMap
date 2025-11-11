#pragma once
//线性探测哈希表
//同状态
enum State {
	STAST_UNUS,//从未使用
	STATE_USING,//正在使用
	STATE_DEL,//元素被删
};
struct Bucket {
	int key;
	State state;//状态
	Bucket(int key=0,State state= STAST_UNUS):key(key),state(state){}
};
class HashMap
{
private:
	Bucket* table_;
	int tableSize;//哈希表长度
	int usebuketnumber;//已经使用桶的个数
public:
};

