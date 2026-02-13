use std::path::Path;
use std::fs::File;

fn main() -> Result<(), Box<dyn std::error::Error>> {
    let path = Path::new("hello-world.txt");
    
    // 创建文件
    File::create(path)?;

    // 1. 设置扩展属性
    let attr_name = "user.my_comment";
    let attr_value = b"This is a secret metadata";
    xattr::set(path, attr_name, attr_value)?;

    // 2. 获取扩展属性
    if let Some(value) = xattr::get(path, attr_name)? {
        let value = String::from_utf8_lossy(&value);
        println!("{}: {}", attr_name, value);
    } else {
        println!("Attribute {} not found", attr_name);
    }

    // 3. 列出所有扩展属性名称
    println!("All xattrs:");
    for name in xattr::list(path)? {
        println!(" - {}", name.to_string_lossy());
    }

    // 4. 删除扩展属性
    xattr::remove(path, attr_name)?;

    // 5. 列出所有扩展属性名称
    println!("All xattrs again:");
    for name in xattr::list(path)? {
        println!(" - {}", name.to_string_lossy());
    }

    // 删除文件
    std::fs::remove_file(path)?;

    Ok(())
}
