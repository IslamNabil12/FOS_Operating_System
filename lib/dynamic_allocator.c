/*
 * dynamic_allocator.c
 *
 *  Created on: Sep 21, 2023
 *      Author: HP
 */
#include <inc/assert.h>
#include <inc/string.h>
#include "../inc/dynamic_allocator.h"


//==================================================================================//
//============================== GIVEN FUNCTIONS ===================================//
//==================================================================================//

//=====================================================
// 1) GET BLOCK SIZE (including size of its meta data):
//=====================================================
__inline__ uint32 get_block_size(void* va)
{
	uint32 *curBlkMetaData = ((uint32 *)va - 1) ;
	return (*curBlkMetaData) & ~(0x1);
}

//===========================
// 2) GET BLOCK STATUS:
//===========================
__inline__ int8 is_free_block(void* va)
{
	uint32 *curBlkMetaData = ((uint32 *)va - 1) ;
	return (~(*curBlkMetaData) & 0x1) ;
}

//===========================
// 3) ALLOCATE BLOCK:
//===========================

void *alloc_block(uint32 size, int ALLOC_STRATEGY)
{
	void *va = NULL;
	switch (ALLOC_STRATEGY)
	{
	case DA_FF:
		va = alloc_block_FF(size);
		break;
	case DA_NF:
		va = alloc_block_NF(size);
		break;
	case DA_BF:
		va = alloc_block_BF(size);
		break;
	case DA_WF:
		va = alloc_block_WF(size);
		break;
	default:
		cprintf("Invalid allocation strategy\n");
		break;
	}
	return va;
}

//===========================
// 4) PRINT BLOCKS LIST:
//===========================

void print_blocks_list(struct MemBlock_LIST list)
{
	cprintf("=========================================\n");
	struct BlockElement* blk ;
	cprintf("\nDynAlloc Blocks List:\n");
	LIST_FOREACH(blk, &list)
	{
		cprintf("(size: %u, isFree: %u)\n", get_block_size(blk),(blk)) ;
	}
	cprintf("=========================================\n");

}
//
////********************************************************************************//
////********************************************************************************//

//==================================================================================//
//============================ REQUIRED FUNCTIONS ==================================//
//==================================================================================//

bool is_initialized = 0;
//==================================
// [1] INITIALIZE DYNAMIC ALLOCATOR:
//==================================
/*void initialize_dynamic_allocator(uint32 daStart, uint32 initSizeOfAllocatedSpace)
{
	//==================================================================================
	//DON'T CHANGE THESE LINES==========================================================
	//==================================================================================
	{
		if (initSizeOfAllocatedSpace % 2 != 0) initSizeOfAllocatedSpace++; //ensure it's multiple of 2
		if (initSizeOfAllocatedSpace == 0)
			return ;
		is_initialized = 1;
	}
	//==================================================================================
	//==================================================================================

	//TODO: [PROJECT'24.MS1 - #04] [3] DYNAMIC ALLOCATOR - initialize_dynamic_allocator
	//COMMENT THE FOLLOWING LINE BEFORE START CODING
	panic("initialize_dynamic_allocator is not implemented yet");
	//Your Code is Here...

}
*/
void initialize_dynamic_allocator(uint32 daStart, uint32 initSizeOfAllocatedSpace)
{
	//==================================================================================
	//DON'T CHANGE THESE LINES==========================================================
	//==================================================================================
	{
		if (initSizeOfAllocatedSpace % 2 != 0) initSizeOfAllocatedSpace++; //ensure it's multiple of 2
		if (initSizeOfAllocatedSpace == 0)
			return ;
		is_initialized = 1;
	}
	//==================================================================================
	//==================================================================================

	//TODO: [PROJECT'24.MS1 - #04] [3] DYNAMIC ALLOCATOR - initialize_dynamic_allocator
	//COMMENT THE FOLLOWING LINE BEFORE START CODING
//	panic("initialize_dynamic_allocator is not implemented yet");
	//Your Code is Here...
   	uint32 *BEG_Block = (uint32 * ) daStart;
		*BEG_Block = 1 ;

		uint32 *END_Block = (uint32 * )  (daStart +  initSizeOfAllocatedSpace - sizeof(int));
		*END_Block = 1 ;
		uint32 *headerblk = (uint32 *) (daStart + sizeof(int));
		*headerblk = initSizeOfAllocatedSpace - 2*sizeof(int);
		uint32 *footerblk = (uint32 *) (daStart +initSizeOfAllocatedSpace-2*sizeof(int));
		*footerblk = initSizeOfAllocatedSpace - 2*sizeof(int);
	//struct BlockElement *firstfreeblock = (struct BlockElement *) (headerblk + sizeof(int));
		struct BlockElement *firstfreeblock = (struct BlockElement *) (daStart +2* sizeof(int));
		LIST_INSERT_HEAD(&freeBlocksList, firstfreeblock);
		cprintf("\nmemory is initialized with size %u, starting from %u and end with%u\n",initSizeOfAllocatedSpace,daStart,END_Block);
//cprintf("free list size:%d",LIST_SIZE(&freeBlocksList));

}
//==================================
// [2] SET BLOCK HEADER & FOOTER:
//==================================
void set_block_data(void* va, uint32 totalSize, bool isAllocated)
{
	//TODO: [PROJECT'24.MS1 - #05] [3] DYNAMIC ALLOCATOR - set_block_data
	//COMMENT THE FOLLOWING LINE BEFORE START CODING
	//panic("set_block_data is not implemented yet");
	//Your Code is Here...
	//if (totalSize % 2 != 0) totalSize++;	//ensure that the size is even (to use LSB as allocation flag)
	//if (totalSize < DYN_ALLOC_MIN_BLOCK_SIZE)
	//	totalSize = DYN_ALLOC_MIN_BLOCK_SIZE ;
	uint32 sz;
	if(isAllocated)
		sz=totalSize|(0x1);
	else if(!isAllocated)
		sz=totalSize;
	//cprintf("\nstart is at %u and total size is %u and sz is %u ", va,totalSize,sz);
	uint32 *headerblk = (uint32 *) (va-sizeof(int));
			*headerblk = sz;
	uint32 *footerblk = (uint32 *) (va +totalSize-2*sizeof(int));
			*footerblk =sz;
	//cprintf("\nheader is %u and footer at %u\n",headerblk,footerblk);
}


//=========================================
// [3] ALLOCATE BLOCK BY FIRST FIT:
//=========================================
void *alloc_block_FF(uint32 size)
{
	//==================================================================================
	//DON'T CHANGE THESE LINES==========================================================
	//==================================================================================
	{
		if (size % 2 != 0) size++;	//ensure that the size is even (to use LSB as allocation flag)
		if (size < DYN_ALLOC_MIN_BLOCK_SIZE)
			size = DYN_ALLOC_MIN_BLOCK_SIZE ;
		if (!is_initialized)
		{
			uint32 required_size = size + 2*sizeof(int) /*header & footer*/ + 2*sizeof(int) /*da begin & end*/ ;
			uint32 da_start = (uint32)sbrk(ROUNDUP(required_size, PAGE_SIZE)/PAGE_SIZE);
			uint32 da_break = (uint32)sbrk(0);
			initialize_dynamic_allocator(da_start, da_break - da_start);
		}
	}
	//==================================================================================
	//==================================================================================

	//TODO: [PROJECT'24.MS1 - #06] [3] DYNAMIC ALLOCATOR - alloc_block_FF
	//COMMENT THE FOLLOWING LINE BEFORE START CODING
	//panic("alloc_block_FF is not implemented yet");
	//Your Code is Here...
	if(size==0)
		return NULL;
	uint32 required_size = size + 2*sizeof(int);
	struct BlockElement* blk ;
	int found=0;
	LIST_FOREACH(blk, &freeBlocksList)
	{
		if(get_block_size(blk)>=required_size){
			found=1;
			uint32 bsize=get_block_size(blk);
			//cprintf("\nbefore insertion of %d ",required_size);
			//cprintf("\nblock size was %u \n",bsize);
			if(bsize>=(required_size+DYN_ALLOC_MIN_BLOCK_SIZE))
			{



				struct BlockElement* blk2=(struct BlockElement*)((uint32)blk+required_size );
				set_block_data(blk,required_size,1);
				set_block_data(blk2,bsize-required_size,0);
				LIST_INSERT_AFTER(&freeBlocksList,blk,blk2);
				//print_blocks_list(freeBlocksList);
				LIST_REMOVE(&freeBlocksList,blk);
				//print_blocks_list(freeBlocksList);

			//	cprintf("after inserting: \n");
			//	print_blocks_list(freeBlocksList);
				return blk;
			}
			else{
				//*blk=((*blk)+1);
				//*(blk+get_block_size(blk)-sizeof(int))=((*blk)+1);
				set_block_data(blk,bsize,1);
				LIST_REMOVE(&freeBlocksList,blk);
			//	cprintf("after inserting block removed: \n");
				//print_blocks_list(freeBlocksList);
				return blk;
			}
		}

	}
	if(found==0){
		uint32 NoPages=ROUNDUP(required_size,PAGE_SIZE)/PAGE_SIZE;
		uint32 res=(uint32)sbrk(NoPages);
		//cprintf("\nresult of sbrk is %u \n",res);
		if((int)res==-1){
			//cprintf("\nres=-1 \n");
			return NULL;
		}
		else{
			//cprintf("\ninside  alloc \n");
			//cprintf("\ninitialized:%d\n",is_initialized);
			uint32* last1=(uint32*)(res-sizeof(int));
			//cprintf("\nlast block is %u \n",last1);
			//cprintf("\ncontent of last block is %u \n",*last1);
			*last1=0;
			struct BlockElement* blk =(struct BlockElement*)((uint32)res);
		//	cprintf("\ninside blk blk is %u \n",(uint32)blk);
			uint32* lastblk =(uint32*)(res+NoPages*(uint32)PAGE_SIZE-sizeof(int));
			*lastblk=1;
			//cprintf("\ninside blk last blk is %u \n",(uint32)lastblk);
			set_block_data(blk,NoPages*PAGE_SIZE,0);
			free_block(blk);
			//cprintf("\nallocated %d \n",(uint32)blk);


			return alloc_block_FF( size);

		}
		return NULL;

	}
	else
		return NULL;
}


//=========================================
// [4] ALLOCATE BLOCK BY BEST FIT:
//=========================================
void *alloc_block_BF(uint32 size)
{
	//TODO: [PROJECT'24.MS1 - BONUS] [3] DYNAMIC ALLOCATOR - alloc_block_BF
	//COMMENT THE FOLLOWING LINE BEFORE START CODING
	panic("alloc_block_BF is not implemented yet");
	//Your Code is Here...


}

//===================================================
// [5] FREE BLOCK WITH COALESCING:
//===================================================
void free_block(void *va)
{
	//TODO: [PROJECT'24.MS1 - #07] [3] DYNAMIC ALLOCATOR - free_block
	//COMMENT THE FOLLOWING LINE BEFORE START CODING
	//panic("free_block is not implemented yet");
	//Your Code is Here...
	if(va==NULL)
		return;
	struct BlockElement* blk =(struct BlockElement*) va;
	uint32 size=get_block_size(blk);
	uint32 *prev_tail=(uint32*)(va-2*sizeof(int));
	uint32 *next_head=(uint32*)(va+size-sizeof(int));
	uint32 size_prev=(*prev_tail)& ~(0x1);
	uint32 size_next=(*next_head)& ~(0x1);
	struct BlockElement* blk_prev;
	struct BlockElement* blk_next;
	bool free_prev,free_next;
	if(size_prev!=0){
		blk_prev=(struct BlockElement*)( va-size_prev);
		free_prev=is_free_block(blk_prev);
	}
	else
		free_prev=0;
	if(size_next!=0){
		blk_next=(struct BlockElement*) (va+size);
		free_next=is_free_block(blk_next);
	}
	else
		free_next=0;

	if(!free_prev&&!free_next){
		set_block_data(blk,size,0);
		if (LIST_SIZE(&freeBlocksList)==0)
					LIST_INSERT_HEAD(&freeBlocksList,blk);
		else{
			struct BlockElement* blk_f ;
			LIST_FOREACH(blk_f, &freeBlocksList)
			{
				if((uint32 *)blk<(uint32 *)blk_f){
					LIST_INSERT_BEFORE(&freeBlocksList,blk_f,blk);
					return;
				}
			}
			LIST_INSERT_TAIL(&freeBlocksList,blk);
		}
	}
	else if(!free_prev&&free_next){
		LIST_INSERT_BEFORE(&freeBlocksList,blk_next,blk);
		LIST_REMOVE(&freeBlocksList,blk_next);
		set_block_data(blk,size+size_next,0);
	}
	else if(free_prev&&!free_next){
		set_block_data(blk_prev,size_prev+size,0);
	}
	else{
		set_block_data(blk_prev,size_prev+size+size_next,0);
		LIST_REMOVE(&freeBlocksList,blk_next);
	}

}

//=========================================
// [6] REALLOCATE BLOCK BY FIRST FIT:
//=========================================
void *realloc_block_FF(void* va, uint32 new_size)
{
	//TODO: [PROJECT'24.MS1 - #08] [3] DYNAMIC ALLOCATOR - realloc_block_FF
	//COMMENT THE FOLLOWING LINE BEFORE START CODING
	//panic("realloc_block_FF is not implemented yet");
	//Your Code is Here...

	if(new_size==0&&va==NULL)
		return NULL;
	else if(new_size==0){

		free_block(va);
		return va;
	}
	else if(va==NULL)
		return alloc_block_FF((uint32)new_size);
	else{
		new_size=new_size+2*sizeof(int);
		struct BlockElement* blk=(struct BlockElement*)va;
		uint32 size=get_block_size(blk);
		if(new_size+2*sizeof(int)==size){
			return va;
		}
		else if(new_size+2*sizeof(int)<size)
		{

			uint32 rem_space=size-new_size;

			if(rem_space>=16){

				struct BlockElement* blk_free=(struct BlockElement*)(va+new_size);
				set_block_data(blk_free,rem_space,0);
				free_block(blk_free);
				set_block_data(blk,new_size,1);
			}

			return va;

		}
		else{

			struct BlockElement* blk_next=(struct BlockElement*)(va+size);
			uint32 req_space=new_size-size;
			uint32 size2=get_block_size(blk_next);
			if(is_free_block(blk_next)&&size2>=req_space){
				LIST_REMOVE(&freeBlocksList,blk_next);
				set_block_data(blk,new_size,1);
				struct BlockElement* blk_new=(struct BlockElement*)(va+new_size);
				set_block_data(blk_new,size2-req_space,0);
				free_block(blk_new);
				return va;

			}
			else{
				struct BlockElement* new_l=(struct BlockElement*) alloc_block_FF(new_size-2*sizeof(int));
				if(new_l==NULL)
					return va;
				else{
					free_block(blk);
					return new_l;
				}
			}

		}
	}
}

/*********************************************************************************************/
/*********************************************************************************************/
/*********************************************************************************************/
//=========================================
// [7] ALLOCATE BLOCK BY WORST FIT:
//=========================================
void *alloc_block_WF(uint32 size)
{
	panic("alloc_block_WF is not implemented yet");
	return NULL;
}

//=========================================
// [8] ALLOCATE BLOCK BY NEXT FIT:
//=========================================
void *alloc_block_NF(uint32 size)
{
	panic("alloc_block_NF is not implemented yet");
	return NULL;
}
