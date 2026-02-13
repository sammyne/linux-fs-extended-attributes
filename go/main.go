package main

import (
	"fmt"
	"log"
	"os"

	"github.com/pkg/xattr"
)

func main() {
	path := "hello-world.txt"

	// 创建测试文件
	if _, err := os.Create(path); err != nil {
		log.Fatalf("Create file: %v", err)
	}
	defer os.Remove(path) // 程序退出前删除文件

	// 自定义属性必须以 "user." 开头（Linux 用户命名空间）
	attrName := "user.my_comment"
	attrValue := []byte("This is a secret metadata from Go")
	newAttrValue := []byte("Updated metadata value from Go")

	// 1. 设置扩展属性
	fmt.Println("[1] Setting xattr...")
	if err := xattr.Set(path, attrName, attrValue); err != nil {
		log.Fatalf("Set xattr: %v", err)
	}
	fmt.Printf("Set %q to %q\n", attrName, attrValue)

	// 2. 获取扩展属性
	fmt.Println("\n[2] Getting xattr...")
	data, err := xattr.Get(path, attrName)
	if err != nil {
		log.Fatalf("Get xattr: %v", err)
	}
	fmt.Printf("Get %q: %s\n", attrName, data)

	// 3. 列出所有扩展属性
	fmt.Println("\n[3] Listing xattrs...")
	list, err := xattr.List(path)
	if err != nil {
		log.Fatalf("List xattr: %v", err)
	}
	fmt.Println("Attributes:")
	for _, name := range list {
		fmt.Println(" -", name)
	}

	// 4. 更新属性（相当于 replace）
	fmt.Println("\n[4] Updating xattr...")
	if err := xattr.Set(path, attrName, newAttrValue); err != nil {
		log.Fatalf("Update xattr: %v", err)
	}
	data, err = xattr.Get(path, attrName)
	if err != nil {
		log.Fatalf("Get updated xattr: %v", err)
	}
	fmt.Printf("Updated value: %s\n", data)

	// 5. 删除属性
	fmt.Println("\n[5] Removing xattr...")
	if err := xattr.Remove(path, attrName); err != nil {
		log.Fatalf("Remove xattr: %v", err)
	}
	fmt.Printf("Removed %q\n", attrName)
}

