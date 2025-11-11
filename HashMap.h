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
int findfirstnum(const int arr[],int size, int target) {
	int i = 0; j = size - 1;
	while (i < j) {
		int mid = (j - i) >> 1 + i;
		if (target == arr[mid])return mid;
		else if (target > arr[mid])j = mid;
		else i = mid + 1;
	}
	return j;
}
class HashMap
{
private:
	Bucket* table_;
	int tableSize;//哈希表长度
	int usebuketnumber;//已经使用桶的个数
	double loadFactor;//装载因子
	//扩容所用素数表

	static int Primes_[10];//
	int primeIdx;//当前使用的素数
public:
	HashMap(int size = Primes_[0], double LoadFactor = 0.75) :
		usebuketnumbe(0)
		, loadFactor(LoadFactor)
		, usebuketnumber
	{
		//把用户传入size，调整最近比较大的素数；
		if (size > Primes_[10])primeTdx = 9;
		else primeTdx = findfirstnum(Primes_,10,size);

		tableSize = Primes_[primeTdx];//设置桶长度
		table_ = new Bucket[tableSize];//初始化分配空间
	}
	~hashMap() {
		delete table_;
		table_ = nullptr;
	}
public:
	bool insert(int key) {
		double factor = usebuketnumber * 1.0 / tableSize;
		if (factor > loadFactor) {
			expend();//扩容操作
		}
		int idx = key % TableSize;
		if (table_[idx].state != STATE_USING) {
			table_[idx].state = STATE_USING;
			table_[idx].key = key;
			return true;
		}
		for (int i = (idx + 1) % tableSize; i != idx; i = (i + 1) % tableSize) {

		}

	}
};

int HashMap::Primes_={3,7,23,27,97,251,443,911,1471,42337}

