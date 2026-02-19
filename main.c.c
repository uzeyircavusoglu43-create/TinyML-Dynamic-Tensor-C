#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

// --- 1. KÜTÜPHANELER VE VERİ YAPILARI ---

// Tensörün desteklediği veri tiplerini tanımlıyoruz
typedef enum {
    FLOAT32,
    FLOAT16, 
    INT8     
} DataType;

// Bellek Tasarrufu Sağlayan Union Yapısı
typedef union {
    float *f32_data;
    uint16_t *f16_data; 
    int8_t *i8_data;
} TensorData;

// Ana Tensör Struct Yapısı
typedef struct {
    DataType type;      
    uint32_t size;      
    TensorData data;    
} Tensor;

// --- 2. BELLEK YÖNETİMİ FONKSİYONLARI ---

// Tensör oluşturma ve bellekte yer ayırma (malloc)
Tensor* create_tensor(DataType type, uint32_t size) {
    Tensor *tensor = (Tensor*)malloc(sizeof(Tensor));
    if (!tensor) return NULL;

    tensor->type = type;
    tensor->size = size;

    switch (type) {
        case FLOAT32:
            tensor->data.f32_data = (float*)malloc(size * sizeof(float));
            break;
        case FLOAT16:
            tensor->data.f16_data = (uint16_t*)malloc(size * sizeof(uint16_t));
            break;
        case INT8:
            tensor->data.i8_data = (int8_t*)malloc(size * sizeof(int8_t));
            break;
    }
    return tensor;
}

// Belleği serbest bırakma (free)
void free_tensor(Tensor *tensor) {
    if (!tensor) return;

    switch (tensor->type) {
        case FLOAT32:
            free(tensor->data.f32_data);
            break;
        case FLOAT16:
            free(tensor->data.f16_data);
            break;
        case INT8:
            free(tensor->data.i8_data);
            break;
    }
    free(tensor);
}

// --- 3. QUANTIZATION (NİCEMLEME) FONKSİYONU ---

// Float32'den Int8'e dönüştürme
Tensor* quantize_f32_to_i8(Tensor *f32_tensor) {
    if (f32_tensor->type != FLOAT32) return NULL;

    uint32_t size = f32_tensor->size;
    Tensor *i8_tensor = create_tensor(INT8, size);

    // Maksimum mutlak değeri bul
    float max_abs = 0.0f;
    for (uint32_t i = 0; i < size; i++) {
        float val = fabs(f32_tensor->data.f32_data[i]);
        if (val > max_abs) max_abs = val;
    }

    // Scale (Ölçek) değerini hesapla
    float scale = max_abs / 127.0f;
    if (scale == 0.0f) scale = 1.0f; 

    // Verileri dönüştür ve yeni tensöre yaz
    for (uint32_t i = 0; i < size; i++) {
        float original_val = f32_tensor->data.f32_data[i];
        i8_tensor->data.i8_data[i] = (int8_t)round(original_val / scale);
    }

    printf("Quantization Tamamlandi. Scale Degeri: %f\n", scale);
    return i8_tensor;
}

// --- 4. ANA PROGRAM (MAIN) VE DEMO ---

int main() {
    printf("--- TinyML Dinamik Tensor Demosu ---\n\n");

    uint32_t tensor_size = 5; 

    // 1. Orijinal Float32 Tensörünü Oluştur
    Tensor *my_float_tensor = create_tensor(FLOAT32, tensor_size);
    
    // Örnek veriler ekle
    my_float_tensor->data.f32_data[0] = 12.5f;
    my_float_tensor->data.f32_data[1] = -5.3f;
    my_float_tensor->data.f32_data[2] = 0.0f;
    my_float_tensor->data.f32_data[3] = 45.1f;
    my_float_tensor->data.f32_data[4] = -32.8f;

    printf("1. Orijinal Float32 Degerleri (Bellek: %lu byte):\n", tensor_size * sizeof(float));
    for (uint32_t i = 0; i < tensor_size; i++) {
        printf("Index %d: %f\n", i, my_float_tensor->data.f32_data[i]);
    }
    printf("\n");

    // 2. Quantization İşlemi Uygula
    Tensor *my_quantized_tensor = quantize_f32_to_i8(my_float_tensor);

    printf("\n2. Quantize Edilmis INT8 Degerleri (Bellek: %lu byte):\n", tensor_size * sizeof(int8_t));
    for (uint32_t i = 0; i < tensor_size; i++) {
        printf("Index %d: %d\n", i, my_quantized_tensor->data.i8_data[i]);
    }
    printf("\n");

    // 3. Belleği Temizle
    free_tensor(my_float_tensor);
    free_tensor(my_quantized_tensor);

    printf("Bellek basariyla serbest birakildi.\n");
    return 0;
}