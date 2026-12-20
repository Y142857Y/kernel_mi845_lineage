int get_pkg_from_apk_dir_path(char *pkg, const char *path)
{
	int len = strlen(path);
	if (len >= KSU_MAX_PACKAGE_NAME || len < 1)
		return -1;

	const char *last_slash = strrchr(path, '/');
	if (!last_slash)
		return -1;

	const char *last_hyphen = strchr(last_slash, '-');
	if (!last_hyphen)
		return -1;

	int pkg_len = last_hyphen - last_slash - 1;
	if (pkg_len >= KSU_MAX_PACKAGE_NAME || pkg_len <= 0)
		return -1;

	memcpy(pkg, last_slash + 1, pkg_len);
	pkg[pkg_len] = '\0';

	return 0;
}

static bool is_manager_pkg(const char *pkg)
{
	return strcmp(pkg, "me.weishu.kernelsu") == 0 ||
	       strcmp(pkg, "com.ripes.kernelsu") == 0;
}

bool is_manager_apk(char *path)
{
	if (unlikely(!path))
		return false;

	char pkg[KSU_MAX_PACKAGE_NAME];

	if (get_pkg_from_apk_dir_path(pkg, path) == 0)
		return is_manager_pkg(pkg);

	const char *names[] = { "me.weishu.kernelsu", "com.ripes.kernelsu" };
	for (size_t i = 0; i < ARRAY_SIZE(names); i++) {
		const char *hit = strstr(path, names[i]);
		if (!hit)
			continue;
		if (hit != path && hit[-1] != '/')
			continue;
		char next = hit[strlen(names[i])];
		if (next == '\0' || next == '/' || next == '-')
			return true;
	}

	return false;
}

#ifdef CONFIG_KSU_DEBUG

int ksu_debug_manager_appid = -1;

#include "manager/manager_identity.h"

static int set_expected_size(const char *val, const struct kernel_param *kp)
{
	int rv = param_set_uint(val, kp);
	ksu_set_manager_appid(ksu_debug_manager_appid);
	pr_info("ksu_manager_appid set to %d\n", ksu_debug_manager_appid);
	return rv;
}

static struct kernel_param_ops expected_size_ops = {
	.set = set_expected_size,
	.get = param_get_uint,
};

module_param_cb(ksu_debug_manager_appid, &expected_size_ops, &ksu_debug_manager_appid, S_IRUSR | S_IWUSR);

#endif
