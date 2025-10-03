#include "i2c.h"
#include "stm32f103xb.h"
#define TX1 6
#define RX1 7
#define TX2 10
#define RX2 11
void i2c_init(I2C_TypeDef* I2Cx){
    if(I2Cx == "I2C1"){
        RCC -> APB2ENR |= RCC_APB2ENR_IOPBEN;
        RCC -> APB1ENR |= RCC_APB1ENR_I2C1EN;
        GPIOB -> CRL &=~ (0xF<<((TX1)*4));
        GPIOB -> CRL &=~ (0xF<<((RX1)*4));
        GPIOB -> CRL |= (0b1101<<((TX1)*4));//salida alternativa open-drive
        GPIOB -> CRL |= (0b1101<<((RX1)*4));//salida alternativa open-drive
    }
    if(I2Cx == "I2C2"){
        RCC -> APB2ENR |= RCC_APB2ENR_IOPBEN;
        RCC -> APB1ENR |= RCC_APB1ENR_I2C2EN;
        GPIOB -> CRH &=~ (0xF<<((TX2%8)*4));
        GPIOB -> CRH &=~ (0xF<<((RX2%8)*4));
        GPIOB -> CRH |= (0b1101<<((TX2%8)*4));//salida alternativa open-drive
        GPIOB -> CRH |= (0b1101<<((RX2%8)*4));//salida alternativa open-drive
    }
    I2Cx->CR1 |= I2C_CR1_PE; // Habilita I2C
    I2Cx->CR2 = 36; // Frecuencia del periférico en MHz
    I2Cx->CCR = 180; // Controla velocidad I2C
    I2Cx->TRISE = 17; // Tiempo de subida máximo permitido
}
void i2c_start(I2C_TypeDef* I2Cx){
    while(!(I2Cx->SR1 & I2C_SR1_SB));
    I2Cx->CR1|=I2C_CR1_START;
}
void i2c_stop(I2C_TypeDef* I2Cx){
    while(!(I2Cx->SR1 & I2C_SR1_STOPF));
    I2Cx->CR1|=I2C_CR1_STOP;
}
void i2c_send_direccion(I2C_TypeDef* I2Cx,char direccion){
    while(!(I2Cx->SR1 & I2C_SR1_ADDR));
    I2Cx->DR = direccion;
}
void i2c_send_byte(I2C_TypeDef* I2Cx, char dato){
    while(!(I2Cx->SR1 & I2C_SR1_TXE));
    I2Cx->DR = dato;
}
char i2c_recibir_byte_ack(I2C_TypeDef* I2Cx){
    while(!(I2Cx->SR1 & I2C_SR1_RXNE));
    I2Cx->CR1|=I2C_CR1_ACK;
    return I2Cx->DR;
}
char i2c_recibir_byte_nack(I2C_TypeDef* I2Cx){
    
}