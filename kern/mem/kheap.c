#include "kheap.h"
#include <inc/memlayout.h>
#include <inc/dynamic_allocator.h>
#include "memory_manager.h"
#define sizearr (KERNEL_HEAP_MAX -KERNEL_HEAP_START)/PAGE_SIZE

uint32 savedalloc[sizearr];
uint32 virsualadd[4*1024*1024];
//savedalloc[sizearr];
//Initialize the dynamic allocator of kernel heap with the given start address, size & limit
//All pages in the given range should be allocated
//Remember: call the initialize_dynamic_allocator(..) to complete the initialization
//Return:
//	On success: 0
//	Otherwise (if no memory OR initial size exceed the given limit): PANIC
int initialize_kheap_dynamic_allocator(uint32 daStart, uint32 initSizeToAllocate, uint32 daLimit)
{
	//TODO: [PROJECT'24.MS2 - #01] [1] KERNEL HEAP - initialize_kheap_dynamic_allocator
	// Write your code here, remove the panic and write your code
	Start = daStart;
	Seg_break=Start+initSizeToAllocate;
	HardLimit=daLimit;
	if(Seg_break>HardLimit)
	{
		panic("initial size exceed the given limit");
	}
	for(uint32 add = Start;add<Seg_break;add+=PAGE_SIZE)
	//for(uint32 add = HardLimit+PAGE_SIZE;add<KERNEL_HEAP_MAX;add+=PAGE_SIZE)
	{
		struct FrameInfo * Ptr_Frame_Info;
		int ret = allocate_frame(&Ptr_Frame_Info);
		if(ret==E_NO_MEM)
		{
			panic("No Memory");
		}
		else {
			int ret1=map_frame(ptr_page_directory,Ptr_Frame_Info,add,PERM_WRITEABLE);
			if(ret1==E_NO_MEM)
			{
				free_frame(Ptr_Frame_Info);
				panic("No Memory");
			}
			virsualadd[(uint32)(to_physical_address(Ptr_Frame_Info)-KERNEL_HEAP_START)/PAGE_SIZE]=add;
		}
	}
	//for(uint32 add = Start;add<Seg_break;add+=PAGE_SIZE)
	/*for(uint32 add = HardLimit+PAGE_SIZE;add<KERNEL_HEAP_MAX;add+=PAGE_SIZE)
	{
		struct FrameInfo * Ptr_Frame_Info;
		int ret = allocate_frame(&Ptr_Frame_Info);
		if(ret==E_NO_MEM)
		{
			panic("No Memory");
		}
		else {
			int ret1=map_frame(ptr_page_directory,Ptr_Frame_Info,add,PERM_WRITEABLE);
			if(ret1==E_NO_MEM)
			{
				free_frame(Ptr_Frame_Info);
				panic("No Memory");
			}
		}
	}*/
	//initialize_dynamic_allocator(Start,Seg_break);
	initialize_dynamic_allocator(Start,Seg_break-Start);
	return 0;
}

void* sbrk(int numOfPages)
{
	/* numOfPages > 0: move the segment break of the kernel to increase the size of its heap by the given numOfPages,
	 * 				you should allocate pages and map them into the kernel virtual address space,
	 * 				and returns the address of the previous break (i.e. the beginning of newly mapped memory).
	 * numOfPages = 0: just return the current position of the segment break
	 *
	 * NOTES:
	 * 	1) Allocating additional pages for a kernel dynamic allocator will fail if the free frames are exhausted
	 * 		or the break exceed the limit of the dynamic allocator. If sbrk fails, return -1
	 */

	//MS2: COMMENT THIS LINE BEFORE START CODING==========
	//return (void*)-1 ;
	//====================================================

	//TODO: [PROJECT'24.MS2 - #02] [1] KERNEL HEAP - sbrk
	// Write your code here, remove the panic and write your code
	uint32 Seg_break1=Seg_break;
	//cprintf("\ninside sbrk seg break is %u\n",Seg_break1);
	if(numOfPages==0)
		{
	//	cprintf("\ninside sbrk page=0 \n");
			return (void *)Seg_break;
		}
	else if(Seg_break+(numOfPages*PAGE_SIZE)>HardLimit)
		{
	//	cprintf("\ninside sbrk page>hardlimit \n");
			return (void *)-1;
		}
	else //if(numOfPages > 0 && Seg_break+(numOfPages*PAGE_SIZE)<HardLimit)
	{
		Seg_break+=((uint32)numOfPages*PAGE_SIZE);
		//cprintf("\ninside sbrk page<hardlimit, new seg break is %u \n",Seg_break);
		for(uint32 add2 =Seg_break1 ;add2<Seg_break;add2+=PAGE_SIZE)
		{
					struct FrameInfo * Ptr_Frame_Info;
					int ret = allocate_frame(&Ptr_Frame_Info);
					if(ret==E_NO_MEM)
					{
						return (void*)-1;
					}
					else {
						int ret1=map_frame(ptr_page_directory,Ptr_Frame_Info,add2,PERM_WRITEABLE);
						if(ret1==E_NO_MEM)
						{
							free_frame(Ptr_Frame_Info);
							return (void*)-1;
						}
					}
					virsualadd[(uint32)(to_physical_address(Ptr_Frame_Info)-KERNEL_HEAP_START)/PAGE_SIZE]=add2;
		}

		return (void*)Seg_break1;
	}


}

//TODO: [PROJECT'24.MS2 - BONUS#2] [1] KERNEL HEAP - Fast Page Allocator

void* kmalloc(unsigned int size)
{
	//TODO: [PROJECT'24.MS2 - #03] [1] KERNEL HEAP - kmalloc
	// Write your code here, remove the panic and write your code
	//kpanic_into_prompt("kmalloc() is not implemented yet...!!");
	// use "isKHeapPlacementStrategyFIRSTFIT() ..." functions to check the current strategy
	uint32 StartOf_Pagealloc=HardLimit+PAGE_SIZE;

	uint32 start=StartOf_Pagealloc;
	uint32 Roundedsize = ROUNDUP(size,PAGE_SIZE);
		 int numofpages= Roundedsize/PAGE_SIZE;
		 int k = 0;
		 uint32*Ptr_Page_Table=NULL;
	if(size<=DYN_ALLOC_MAX_BLOCK_SIZE)
		return alloc_block_FF(size);
	if(StartOf_Pagealloc + Roundedsize > KERNEL_HEAP_MAX)
		{
			return NULL;
		}
	else
		{
		while(StartOf_Pagealloc <KERNEL_HEAP_MAX&&k!=numofpages)
					 			{

					 			struct FrameInfo * Ptr_Frame_Info1 = get_frame_info(ptr_page_directory,StartOf_Pagealloc,&Ptr_Page_Table);
						if(Ptr_Frame_Info1!=NULL)
					 			{
					 			StartOf_Pagealloc+=PAGE_SIZE;
					 			k=0;
					 			start=StartOf_Pagealloc;
					 			}
					 			else{
					 				StartOf_Pagealloc+=PAGE_SIZE;
					 				k++;
					 			}
					 			}
		if(k==numofpages)
		{
			 for(uint32 i = start ; i<start+Roundedsize;i+=PAGE_SIZE)
			 {
				 struct FrameInfo * Ptr_Frame_Info;
				 int ret = allocate_frame(&Ptr_Frame_Info);
				 if(ret==E_NO_MEM)
				 		{
				 			panic("No Memory");

				 		}
				 		else {
				 			uint32*Ptr_Page_Table=NULL;
				 			int ret1=map_frame(ptr_page_directory,Ptr_Frame_Info,i,PERM_WRITEABLE);
				 			if(ret1==E_NO_MEM)
				 			{
				 				free_frame(Ptr_Frame_Info);
				 				panic("No Memory");
				 			}
				 		}
				 virsualadd[(uint32)(to_physical_address(Ptr_Frame_Info)-KERNEL_HEAP_START)/PAGE_SIZE]=i;

			 }
		}
		else{
			return NULL;
		}



		}

	savedalloc[(start-KERNEL_HEAP_START)/PAGE_SIZE]=numofpages;
	return (void*)start;
}

void kfree(void* virtual_address)
{
	//TODO: [PROJECT'24.MS2 - #04] [1] KERNEL HEAP - kfree
	// Write your code here, remove the panic and write your code
//	panic("kfree() is not implemented yet...!!");
	uint32*Ptr_Page_Table=NULL;
	uint32 indexarr = ((uint32)virtual_address-KERNEL_HEAP_START)/PAGE_SIZE;
	    //struct FrameInfo * Ptr_Frame_Info1 = get_frame_info(ptr_page_directory,virtual_address,&Ptr_Page_Table);
	if(isKHeapPlacementStrategyFIRSTFIT()){
	if((uint32)virtual_address<=HardLimit ){
	    free_block(virtual_address);
	    virsualadd[(uint32)(virtual_address-KERNEL_HEAP_START)/PAGE_SIZE]=0;
	    }
	else //if((uint32)virtual_address>HardLimit+PAGE_SIZE &&(uint32)virtual_address<KERNEL_HEAP_MAX)
	{

	if(savedalloc[indexarr]==0){
	    panic("invalid address!");
	}
	else{
		for(int i = 0; i< savedalloc[indexarr];i++)
		{
			uint32 add=(uint32)(virtual_address+(i*PAGE_SIZE));
			struct FrameInfo * Ptr_Frame_Info1 = get_frame_info(ptr_page_directory,add,&Ptr_Page_Table);
			free_frame(Ptr_Frame_Info1);
			unmap_frame( ptr_page_directory,add);
			 virsualadd[(uint32)(to_physical_address(Ptr_Frame_Info1)-KERNEL_HEAP_START)/PAGE_SIZE]=0;
			//cprintf("\nvirual add %u and i is %d\n",add,i);
		}
		//cprintf("\nend for\n");
		return;
	}


	    //pd_clear_page_dir_entry( ptr_page_directory, (uint32) virtual_address);
	}
	}else{
	    panic("kfree() bestfirst is not implemented yet...!!");
	}
	//you need to get the size of the given allocation using its address
	//refer to the project presentation and documentation for details

}

unsigned int kheap_physical_address(unsigned int virtual_address)
{
	//TODO: [PROJECT'24.MS2 - #05] [1] KERNEL HEAP - kheap_physical_address
	// Write your code here, remove the panic and write your code
	//panic("kheap_physical_address() is not implemented yet...!!");
	uint32*ptr_page_table = NULL;
	uint32 offset = virtual_address & 0xFFF ;
	 get_page_table(ptr_page_directory,virtual_address,&ptr_page_table);
	 if(ptr_page_table == NULL)
	 	 {
	 		 return 0 ;
     	 }

	uint32 table_entry =ptr_page_table[PTX(virtual_address)];
	if (table_entry == 0)
	{
		return 0;
	}
	uint32 frameno = table_entry & 0xFFFFF000;
	uint32 phyadd = frameno | offset;

	return phyadd;
//	 struct FrameInfo *framee= get_frame_info(ptr_page_directory,virtual_address,&ptr_page_table) ;
//
//		uint32 phaddress = to_physical_address(framee) | offset;
//		 return phaddress;

	//return the physical address corresponding to given virtual_address
	//refer to the project presentation and documentation for details

	//EFFICIENT IMPLEMENTATION ~O(1) IS REQUIRED ==================
}


unsigned int kheap_virtual_address(unsigned int physical_address)
{
	//TODO: [PROJECT'24.MS2 - #06] [1] KERNEL HEAP - kheap_virtual_address
	// Write your code here, remove the panic and write your code
	//panic("kheap_virtual_address() is not implemented yet...!!");
	 if(virsualadd[(physical_address-KERNEL_HEAP_START)/PAGE_SIZE]==0)
		return 0;
	else
		return (virsualadd[(uint32)(physical_address-KERNEL_HEAP_START)/PAGE_SIZE]&0xFFFFF000)|((uint32)physical_address&0xFFF);
	//return the virtual address corresponding to given physical_address
	//refer to the project presentation and documentation for details

	//EFFICIENT IMPLEMENTATION ~O(1) IS REQUIRED ==================
}
//=================================================================================//
//============================== BONUS FUNCTION ===================================//
//=================================================================================//
// krealloc():

//	Attempts to resize the allocated space at "virtual_address" to "new_size" bytes,
//	possibly moving it in the heap.
//	If successful, returns the new virtual_address, if moved to another loc: the old virtual_address must no longer be accessed.
//	On failure, returns a null pointer, and the old virtual_address remains valid.

//	A call with virtual_address = null is equivalent to kmalloc().
//	A call with new_size = zero is equivalent to kfree().

void *krealloc(void *virtual_address, uint32 new_size)
{
	//TODO: [PROJECT'24.MS2 - BONUS#1] [1] KERNEL HEAP - krealloc
	// Write your code here, remove the panic and write your code
	return NULL;
	panic("krealloc() is not implemented yet...!!");
}
