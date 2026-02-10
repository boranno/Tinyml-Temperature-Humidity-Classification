#include <DHT.h>
#include <Simple_Tinyml_Example_inferencing.h> // Your new library

#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// Static buffer for features
static float features[2];

// Callback function to provide signal data
int raw_feature_get_data(size_t offset, size_t length, float *out_ptr)
{
    memcpy(out_ptr, features + offset, length * sizeof(float));
    return 0;
}

void setup()
{
    Serial.begin(115200);
    dht.begin();
    Serial.println("Edge Impulse TinyML running on ESP32");
}

void loop()
{
    // Read sensor values
    features[0] = dht.readTemperature(); // Celsius
    features[1] = dht.readHumidity();    // %

    // Check for valid reading
    if (isnan(features[0]) || isnan(features[1]))
    {
        Serial.println("Failed to read from DHT sensor!");
        delay(2000);
        return;
    }

    // Create signal from features
    signal_t signal;
    signal.total_length = 2;
    signal.get_data = &raw_feature_get_data;

    // Run inference
    ei_impulse_result_t result = {0};
    EI_IMPULSE_ERROR err = run_classifier(&signal, &result, false);

    if (err != EI_IMPULSE_OK)
    {
        Serial.print("Error running inference: ");
        Serial.println(err);
        delay(2000);
        return;
    }

    // Print results
    Serial.print("Temperature: ");
    Serial.print(features[0]);
    Serial.print(" °C, ");
    Serial.print("Humidity: ");
    Serial.print(features[1]);
    Serial.println(" %");

    for (size_t i = 0; i < EI_CLASSIFIER_LABEL_COUNT; i++)
    {
        Serial.print(result.classification[i].label);
        Serial.print(": ");
        Serial.println(result.classification[i].value, 4);
    }

    Serial.println("-----------------------------");
    delay(3000);
}