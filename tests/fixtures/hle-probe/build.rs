fn main() {
    println!("cargo:rustc-link-arg-cdylib=/DELAYLOAD:VICEberg-probe-delayed.dll");
    println!("cargo:rustc-link-lib=delayimp");
}
