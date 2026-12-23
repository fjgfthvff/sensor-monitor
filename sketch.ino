#include "ring_buffer.h"

const uint8_t SENSOR_PIN = A0;
const uint8_t BUTTON_PIN = 2;
const uint8_t GREEN_LED  = 8;
const uint8_t RED_LED    = 9;
const uint16_t ALARM_LEVEL = 700;

/* A union lets us view the same memory as fields or as raw bytes */
typedef union {
    struct {
        uint16_t average;
        uint8_t  alarm;
    } fields;
    uint8_t bytes[3];
} Packet;

typedef void (*StateHandler)(void);   /* function pointer */

static void show_normal(void)
{
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
}

static void show_alarm(void)
{
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
}

static const StateHandler handlers[] = { show_normal, show_alarm };

static RingBuffer history;

static void send_packet(const Packet *p)
{
    uint8_t checksum = 0;
    Serial.print(F("PKT "));
    for (uint8_t i = 0; i < sizeof(p->bytes); i++) {
        checksum ^= p->bytes[i];
        Serial.print(p->bytes[i], HEX);
        Serial.print(' ');
    }
    Serial.print(F("CHK "));
    Serial.println(checksum, HEX);
}

static void print_history(void)
{
    Serial.println(F("--- history (oldest first) ---"));
    for (uint8_t i = 0; i < history.count; i++) {
        const Reading *r = rb_get(&history, i);
        Serial.print(r->time_ms);
        Serial.print(F(" ms : "));
        Serial.println(r->raw);
    }
}

void setup(void)
{
    Serial.begin(9600);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(GREEN_LED, OUTPUT);
    pinMode(RED_LED, OUTPUT);
    rb_init(&history);
}

void loop(void)
{
    static uint32_t last_sample = 0;
    static uint32_t last_change = 0;
    static uint8_t last_raw_button = HIGH;
    static uint8_t button = HIGH;
    uint32_t now = millis();

    /* Sample once a second without blocking */
    if (now - last_sample >= 1000) {
        last_sample = now;

        Reading r = { now, (uint16_t)analogRead(SENSOR_PIN) };
        rb_push(&history, &r);

        Packet p;
        p.fields.average = rb_average(&history);
        p.fields.alarm = p.fields.average > ALARM_LEVEL;

        handlers[p.fields.alarm]();
        send_packet(&p);
    }

    /* Debounced button: act once per press */
    uint8_t raw_button = digitalRead(BUTTON_PIN);
    if (raw_button != last_raw_button) {
        last_raw_button = raw_button;
        last_change = now;
    }
    if (now - last_change > 30 && raw_button != button) {
        button = raw_button;
        if (button == LOW) {
            print_history();
        }
    }
}