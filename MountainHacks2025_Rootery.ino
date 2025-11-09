#include <dht_nonblocking.h>
#include <LiquidCrystal.h>
#define DHT_SENSOR_TYPE DHT_TYPE_11

static const int DHT_SENSOR_PIN = 2;
DHT_nonblocking dht_sensor( DHT_SENSOR_PIN, DHT_SENSOR_TYPE );
const int waterSensorPin = A0;
const int photoResistorPin = A1;

// initialize the library with the numbers of the interface pins
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(waterSensorPin, INPUT);
  pinMode(photoResistorPin, INPUT);
  
  lcd.begin(16, 2);
}

static bool measure_environment( float *temperature, float *humidity )
{
  static unsigned long measurement_timestamp = millis( );

  /* Measure once every four seconds. */
  if( millis( ) - measurement_timestamp > 3000ul )
  {
    if( dht_sensor.measure( temperature, humidity ) == true )
    {
      measurement_timestamp = millis( );
      return( true );
    }
  }
  return( false );
}


void loop() {

  int sensorValue = analogRead(waterSensorPin);

  float temperature;
  float humidity;

  int lightlevel = analogRead(photoResistorPin);
  float lightpercent=(lightlevel / 1023.0) * 100;

  if( measure_environment( &temperature, &humidity ) == true )
  {
    Serial.print( "T = " );
    Serial.print( temperature, 1 );
    Serial.print( " deg. C, H = " );
    Serial.print( humidity, 1 );
    Serial.println( "%" );

    Serial.print("Water Level: ");
    Serial.println(sensorValue);

    Serial.print("Light: ");
    Serial.print(lightpercent);
    Serial.println("%");

    lcd.setCursor(0, 0);
    lcd.print("T:");
    lcd.setCursor(2, 0);
    lcd.print(temperature);
    lcd.setCursor(6, 0);
    lcd.print("C H: ");
    lcd.setCursor(10,0);
    lcd.print(humidity);
    lcd.setCursor(15, 0);
    lcd.print("%");
    lcd.setCursor(0,1);
    lcd.print("W:");
    lcd.setCursor(2, 1);
    lcd.print(sensorValue);
    lcd.setCursor(5, 1);
    lcd.print("   L:");
    lcd.setCursor(10, 1);
    lcd.print(lightpercent);
    lcd.setCursor(15, 1);
    lcd.print("%");

    if (temperature < 12){
      lcd.print("Temp too low!");
    } else if(temperature > 29){
      lcd.print("Temp too high!");
    } else if (humidity > 60){
      lcd.print("Hum too high!");
    } else if(humidity < 30){
      lcd.print("Hum too low!");
    } else if (sensorValue < 100){
      lcd.print("Water your plant!");
    } else if (lightpercent < 50){
      lcd.print("Light too low!");
    }
  }
}
