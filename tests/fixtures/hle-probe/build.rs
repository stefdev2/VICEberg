fn main() {
    println!("cargo:rustc-link-arg-cdylib=/DELAYLOAD:ICEBERG-probe-delayed.dll");
    println!("cargo:rustc-link-lib=delayimp");
}
