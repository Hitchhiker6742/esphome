#include "uponor_smatrix_sensor_I143.h"
#include "esphome/core/log.h"

#include <cinttypes>

namespace esphome::uponor_smatrix145 {

ESPHOME_LOG_TAG(TAG, "uponor_smatrix145.sensor");

void UponorSmatrixSensorI143::dump_child_config() {
  ESP_LOGCONFIG(TAG, "Uponor Smatrix Timer I143\n"
//                     "  Device address: 0x%08X", this->address_);
                     "  Device address: 0x%08" PRIX32,
                     this->address_);
  //LOG_SENSOR("  ", "Temperature", this->temperature_sensor_);
  //LOG_SENSOR("  ", "External Temperature", this->external_temperature_sensor_);
  //LOG_SENSOR("  ", "Humidity", this->humidity_sensor_);
  //LOG_SENSOR("  ", "Target Temperature", this->target_temperature_sensor_);
}

void UponorSmatrixSensorI143::on_device_data(const UponorSmatrixData *data, size_t data_len) {
  ESP_LOGI("I143", "Data received");
  for (size_t i = 0; i < data_len; i++) {
    switch (data[i].id) {
      case UPONOR_ID_ROOM_TEMP:
        PUBLISH_STATE(this->temperature_sensor_, raw_to_celsius(data[i].value));  
        //if (this->temperature_sensor_ != nullptr)
        //  this->temperature_sensor_->publish_state(raw_to_celsius(data[i].value));
        break;
      case UPONOR_ID_EXTERNAL_TEMP:
        PUBLISH_STATE(this->external_temperature_sensor_, raw_to_celsius(data[i].value));
        //if (this->external_temperature_sensor_ != nullptr)
        //  this->external_temperature_sensor_->publish_state(raw_to_celsius(data[i].value));
        break;
      case UPONOR_ID_HUMIDITY:
        PUBLISH_STATE(this->humidity_sensor_, data[i].value & 0x00FF);
        //if (this->humidity_sensor_ != nullptr)
        //  this->humidity_sensor_->publish_state(data[i].value & 0x00FF);
        break;
      case UPONOR_ID_TARGET_TEMP:
	    //ESP_LOGI("   ", "Target Temperature 0x%04X", data[i].value);
        PUBLISH_STATE(this->target_temperature_sensor_, raw_to_celsius(data[i].value));
        //if (this->target_temperature_sensor_ != nullptr)
        //  this->target_temperature_sensor_->publish_state(raw_to_celsius(data[i].value));
        break;
    }
  }
}

}  // namespace esphome::uponor_smatrix145
