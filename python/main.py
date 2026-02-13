import sys
import xattr
import os


def main():
    path = "hello-world.txt"

    # 创建测试文件
    try:
        open(path, "w").close()
    except OSError as e:
        print(f"Error creating file: {e}", file=sys.stderr)
        return

    try:
        attr_name = "user.my_comment"
        attr_value = b"This is a secret metadata from Python"
        new_attr_value = b"Updated metadata value from Python"
        
        # xattr = xattr(path)

        # 1. 设置扩展属性
        print("[1] Setting xattr...")
        try:
            xattr.setxattr(path, attr_name, attr_value)
            print(f"Set {attr_name!r} to {attr_value!r}")
        except OSError as e:
            print(f"Error setting xattr: {e}", file=sys.stderr)
            return

        # 2. 获取扩展属性
        print("\n[2] Getting xattr...")
        try:
            value = xattr.getxattr(path, attr_name)
            print(f"Get {attr_name!r}: {value!r}")
        except OSError as e:
            print(f"Error getting xattr: {e}", file=sys.stderr)

        # 3. 列出所有扩展属性
        print("\n[3] Listing xattrs...")
        try:
            attrs = xattr.listxattr(path)
            print("Attributes:")
            for name in attrs:
                # name 是 bytes，需要解码成 str
                print(" -", name)
        except OSError as e:
            print(f"Error listing xattrs: {e}", file=sys.stderr)

        # 4. 更新属性（相当于 replace）
        print("\n[4] Updating xattr...")
        try:
            xattr.setxattr(path, attr_name, new_attr_value)
            value = xattr.getxattr(path, attr_name)
            print(f"Updated value: {value!r}")
        except OSError as e:
            print(f"Error updating xattr: {e}", file=sys.stderr)

        # 5. 删除属性
        print("\n[5] Removing xattr...")
        try:
            xattr.removexattr(path, attr_name)
            print(f"Removed {attr_name!r}")
        except OSError as e:
            print(f"Error removing xattr: {e}", file=sys.stderr)
    finally:
        # 程序退出前删除文件
        try:
            os.remove(path)
        except OSError as e:
            print(f"Error removing file: {e}", file=sys.stderr)


if __name__ == "__main__":
    main()
