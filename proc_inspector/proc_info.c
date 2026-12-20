#include <linux/kernel.h>
#include <linux/syscalls.h>
#include <linux/sched.h>
#include <linux/sched/signal.h>
#include <linux/pid.h>
#include <linux/uaccess.h>
#include <linux/rcupdate.h>
#include <linux/mm.h>

struct proc_info {
    pid_t pid;
    pid_t ppid;
    long state;
    int prio;
    int nice_val;
    unsigned long nvcsw;
    unsigned long nivcsw;
    unsigned long vm_size;
    char comm[16];
};

SYSCALL_DEFINE2(get_proc_info, pid_t, target_pid, struct proc_info __user *, user_buf)
{
    struct task_struct *task;
    struct proc_info kinfo;

    if (!user_buf)
        return -EINVAL;

    rcu_read_lock();
    task = pid_task(find_vpid(target_pid), PIDTYPE_PID);
    if (!task) {
        rcu_read_unlock();
        return -ESRCH;
    }

    kinfo.pid = task->pid;
    kinfo.ppid = task->real_parent ? task->real_parent->pid : 0;
    kinfo.state = task->__state;
    kinfo.prio = task->prio;
    kinfo.nice_val = task_nice(task);
    kinfo.nvcsw = task->nvcsw;
    kinfo.nivcsw = task->nivcsw;
    kinfo.vm_size = task->mm ? task->mm->total_vm : 0;
    get_task_comm(kinfo.comm, task);

    rcu_read_unlock();

    if (copy_to_user(user_buf, &kinfo, sizeof(struct proc_info)))
        return -EFAULT;

    return 0;
}
