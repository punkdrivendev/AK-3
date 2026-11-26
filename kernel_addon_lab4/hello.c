
/*
 * Copyright (c) 2017, GlobalLogic Ukraine LLC
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *    This product includes software developed by the GlobalLogic.
 * 4. Neither the name of the GlobalLogic nor the
 *    names of its contributors may be used to endorse or promote products
 *    derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY GLOBALLOGIC UKRAINE LLC ``AS IS`` AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL GLOBALLOGIC UKRAINE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/errno.h>

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Hello world kernel module");

static uint count = 1;
module_param(count, uint, 0444);
MODULE_PARM_DESC(count, "Number of greetings");

struct hello_event {
	struct list_head list;
	ktime_t time;
};

static LIST_HEAD(events);

static struct hello_event *memory_alloc(void)
{
	struct hello_event *ptr;

	ptr = kmalloc(sizeof(*ptr), GFP_KERNEL);

	if (!ptr) {
		pr_err("Struct memory allocation failed\n");
		return NULL;
	}

	return ptr;
}

static int check_greetings(uint count)
{
	if (count == 0 || (count >= 5 && count <= 10)) {
		pr_warn("I think you are overstaying your welcome\n");
	} else if (count > 10) {
		pr_err("Too many greetings requested (>10)\n");
		return -EINVAL;
	}

	return 0;
}

static void clear_events(void)
{
	struct hello_event *ptr;
	struct hello_event *tmp;

	list_for_each_entry_safe(ptr, tmp, &events, list) {
		pr_info("Event time: %lld ns\n",
			(long long)ktime_to_ns(ptr->time));

		list_del(&ptr->list);
		kfree(ptr);
	}
}

static int __init hello_init(void)
{
	struct hello_event *event_pointer;
	uint i;
	int ret;

	ret = check_greetings(count);

	if (ret)
		return ret;

	for (i = 0; i < count; i++) {
		event_pointer = memory_alloc();

		if (!event_pointer) {
			clear_events();
			return -ENOMEM;
		}

		event_pointer->time = ktime_get();

		list_add_tail(&event_pointer->list, &events);

		pr_info("Hello, world!\n");
	}

	return 0;
}

static void __exit hello_exit(void)
{
    clear_events();
}

module_init(hello_init);
module_exit(hello_exit);
