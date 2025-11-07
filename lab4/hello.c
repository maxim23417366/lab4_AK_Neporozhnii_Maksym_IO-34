/*
*Copyright (c) 2017, GlobalLogic Ukraine LLC
*All rights reserved.


*Redistribution and use in source and binary forms, with or without
*modification, are permitted provided that the following conditions are met:
*1. Redistributions of source code must retain the above copyright
*notice, this list of conditions and the following disclaimer.
*2. Redistributions in binary form must reproduce the above copyright
*notice, this list of conditions and the following disclaimer in the
*documentation and/or other materials provided with the distribution.
*3. All advertising materials mentioning features or use of this software
*must display the following acknowledgement:
*This product includes software developed by the GlobalLogic.
*4. Neither the name of the GlobalLogic nor the
*names of its contributors may be used to endorse or promote products
*derived from this software without specific prior written permission.
*
*
*THIS SOFTWARE IS PROVIDED BY GLOBALLOGIC UKRAINE LLC ``AS IS`` AND ANY
*EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
*WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
*DISCLAIMED. IN NO EVENT SHALL GLOBALLOGIC UKRAINE LLC BE LIABLE FOR ANY
*DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
*(INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
*LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
*ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
*(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
*SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

#include <linux/init.h>
#include <linux/module.h> 
#include <linux/printk.h> 
#include <linux/moduleparam.h> 
#include <linux/errno.h> 
#include <linux/list.h> 
#include <linux/ktime.h> 
#include <linux/slab.h>


MODULE_AUTHOR("Serhii Popovych <serhii.popovych@globallogic.com>"); 
MODULE_DESCRIPTION("Hello, world in Linux Kernel Training"); 
MODULE_LICENSE("Dual BSD/GPL");

static uint repeat_count = 1; 
module_param(repeat_count, uint, 0644);
MODULE_PARM_DESC(repeat_count, "The number of times to print 'Hello, world!'");

struct event_data { 
struct list_head list; 
ktime_t timestamp;
};
static LIST_HEAD(hello_list); 
static int __init hello_init(void)
{
	int i;

	if (repeat_count > 10) {
	  printk(KERN_ERR "Error: repeat_count (%u) is too high.\n", repeat_count); 
	return -EINVAL;
}

if (repeat_count == 0 || (repeat_count >= 5 && repeat_count <= 10)) { 
    printk(KERN_WARNING "Warning: repeat_count (%u) is suboptimal.\n",
repeat_count);
}

for (i = 0; i < repeat_count; i++) { struct event_data *entry;
	entry = kmalloc(sizeof(*entry), GFP_KERNEL); if (!entry) {
	printk(KERN_ERR "Failed to allocate memory. Cleaning up.\n");
 	return -ENOMEM;
	}
	entry->timestamp = ktime_get(); 
	list_add_tail(&entry->list, 
	&hello_list);
	printk(KERN_EMERG "Hello, world! (%d/%u)\n", i + 1, repeat_count);
	}
return 0;
}

static void __exit hello_exit(void)
{
	struct event_data *entry, *tmp; 
	int count = 0;

	printk(KERN_EMERG "Starting module cleanup and printing timestamps...\n"); list_for_each_entry_safe(entry, tmp, &hello_list, list) {
		printk(KERN_EMERG "Event %d time (ns): %lld\n", 
++count, ktime_to_ns(entry->timestamp));
		list_del(&entry->list); 
		kfree(entry);
}

printk(KERN_EMERG "Module cleanup finished.\n");
}

module_init(hello_init); 
module_exit(hello_exit);
