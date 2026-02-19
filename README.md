# 🧠 TinyML Dynamic Tensor in C

Bu proje, RAM kısıtlı gömülü sistemler (Arduino, ESP32 vb.) ve TinyML uygulamaları için C dilinde geliştirilmiş bellek dostu, dinamik bir tensör veri yapısıdır. Proje süreci, **Agentic Kodlama** (LLM destekli iteratif geliştirme) yaklaşımıyla yürütülmüştür.

## 🚀 Projenin Amacı ve Yaklaşım
Yapay zeka modellerini mikrodenetleyicilerde çalıştırırken standart 32-bit Float dizileri kullanmak cihaz belleğini hızla tüketir. Bu proje, bellekten tasarruf sağlamak amacıyla `Union` yapısını kullanarak aynı veri alanında ihtiyaca göre `FLOAT32`, `FLOAT16` veya `INT8` (Quantized) verilerini saklayabilen primitif (ilkel) bir bellek yönetim mimarisi sunar.

## 📚 Kullanılan Temel Kavramlar

* **Tensör (Tensor):** Çok boyutlu veri dizileridir. Yapay zeka modellerinde ağırlıkların (weights) ve sensör girişlerinin donanım üzerinde işlenmesi için temel veri yapısıdır.
* **Union ve Tip Dönüşümü (Type Casting):** C dilindeki `union` yapısı sayesinde, bir tensör içindeki işaretçiler (pointers) aynı bellek adresini paylaşır. Bu sayede her veri tipi için ayrı 32-bit'lik bir alan ayırmak yerine, istenen veri tipine göre bellek tahsisi (malloc) yapılarak ciddi RAM optimizasyonu sağlanır.
* **Quantization (Nicemleme):** `-X.XX` ile `+Y.YY` arasındaki 32-bit küsuratlı değerlerin, bir ölçekleme (scale) çarpanı bulunarak `-128` ile `+127` arasındaki 8-bit tam sayılara (INT8) dönüştürülmesi işlemidir. Bu dönüşüm, modelin hassasiyetinden minimum ödün vererek bellek kullanımını **%75 oranında** azaltmaktadır.

## 🛠️ Kurulum ve Çalıştırma
Projeyi derlemek ve test etmek için sisteminizde GCC derleyicisinin kurulu olması gerekmektedir.

```bash
# Depoyu klonlayın
git clone [https://github.com/uzeyircavusoglu43-create/TinyML-Dynamic-Tensor-C.git](https://github.com/uzeyircavusoglu43-create/TinyML-Dynamic-Tensor-C.git)

# Kodu derleyin
gcc main.c -o tensor_demo

# Uygulamayı çalıştırın
./tensor_demo
