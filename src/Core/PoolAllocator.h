#pragma once

// class Tを最大MAXSIZE個確保可能なPoolAllocator
template<class T, size_t MAXSIZE> class PoolAllocator
{
public:
	PoolAllocator()
	{
		// プールのメモリを確保
		pool = new Block[MAXSIZE];

		// フリーリスト(:プール内で空いている領域を管理するための連結リスト)を定義
		free_list_head_	= pool;				// フリーリストの先頭をプールの先頭に設定
		Block* current	= free_list_head_;	// 現在のノードをフリーリストの先頭に設定

		for (size_t i = 0; i < MAXSIZE - 1; ++i)
		{
			current->next	= &pool[i+1];
			current			= current->next;
		}

		current->next = nullptr;
	}

	// デストラクタ
	~PoolAllocator()
	{
		delete[](pool);
	}

	T* Alloc()
	{
		if (free_list_head_ == nullptr)
		{
			return nullptr; // フリーリストが空ならnullptrを返す
		}

		Block* alloc_node	= free_list_head_;
		free_list_head_		= free_list_head_->next;

		return &alloc_node->data;
	}

	void Free(T* addr)
	{
		if (addr == nullptr)
		{
			return; // nullptrの場合は何もしない
		}

		// addrをフリーリストに戻す処理(:addrをBlockとして連結リストの先頭にする)を実装
		Block* addr_node_	= reinterpret_cast<Block*>(addr);
		addr_node_->next	= free_list_head_;
		free_list_head_		= addr_node_;
	}

private:
	union Block {
		T data;			// T型のデータを置くための領域
		Block* next;	// 次のブロックへのポインタ

		Block() : next(nullptr) {}
		~Block() {}
	};

	Block* pool = nullptr;				// プールのメモリ確保用ポインタ
	Block* free_list_head_ = nullptr;	// フリーリストのヘッドを保持
};
