// This header should not be used outside of pkg_observer.c!

#include <linux/version.h>
#include <linux/fsnotify_backend.h>

/*
 * Select the fsnotify API by what the kernel provides, not only by
 * LINUX_VERSION_CODE: a tree may carry fs/notify from a newer release than
 * its version number. FSNOTIFY_GROUP_USER came with the flags argument of
 * fsnotify_alloc_group() (v6.0), after handle_inode_event (v5.10) and the
 * struct qstr file name (v5.2), so its presence implies all three.
 */
#ifdef FSNOTIFY_GROUP_USER
#define KSU_FSNOTIFY_VERSION KERNEL_VERSION(6, 0, 0)
#else
#define KSU_FSNOTIFY_VERSION LINUX_VERSION_CODE
#endif

#if KSU_FSNOTIFY_VERSION >= KERNEL_VERSION(5, 2, 0)
typedef const struct qstr *ksu_fname_t;
#define ksu_fname_len(f) ((f)->len)
#define ksu_fname_arg(f) ((f)->name)
#else
typedef const unsigned char *ksu_fname_t;
#define ksu_fname_len(f) (strlen(f))
#define ksu_fname_arg(f) (f)
#endif

#if KSU_FSNOTIFY_VERSION >= KERNEL_VERSION(5, 9, 0)
#define KSU_DECL_FSNOTIFY_OPS(name)                                            \
	int name(struct fsnotify_mark *mark, u32 mask, struct inode *inode,    \
		 struct inode *dir, const struct qstr *file_name, u32 cookie)
#elif KSU_FSNOTIFY_VERSION >= KERNEL_VERSION(5, 2, 0)
#define KSU_DECL_FSNOTIFY_OPS(name)                                            \
	int name(struct fsnotify_group *group, struct inode *inode, u32 mask,  \
		 const void *data, int data_type, ksu_fname_t file_name,       \
		 u32 cookie, struct fsnotify_iter_info *iter_info)
#elif LINUX_VERSION_CODE >= KERNEL_VERSION(4, 18, 0)
#define KSU_DECL_FSNOTIFY_OPS(name)                                            \
	int name(struct fsnotify_group *group, struct inode *inode, u32 mask,  \
		 const void *data, int data_type, ksu_fname_t file_name,       \
		 u32 cookie, struct fsnotify_iter_info *iter_info)
#elif LINUX_VERSION_CODE >= KERNEL_VERSION(4, 12, 0)
#define KSU_DECL_FSNOTIFY_OPS(name)                                            \
	int name(struct fsnotify_group *group, struct inode *inode,            \
		 struct fsnotify_mark *inode_mark,                             \
		 struct fsnotify_mark *vfsmount_mark, u32 mask,                \
		 const void *data, int data_type, ksu_fname_t file_name,       \
		 u32 cookie, struct fsnotify_iter_info *iter_info)
#else
#define KSU_DECL_FSNOTIFY_OPS(name)                                            \
	int name(struct fsnotify_group *group, struct inode *inode,            \
		 struct fsnotify_mark *inode_mark,                             \
		 struct fsnotify_mark *vfsmount_mark, u32 mask, void *data,    \
		 int data_type, ksu_fname_t file_name, u32 cookie)
#endif