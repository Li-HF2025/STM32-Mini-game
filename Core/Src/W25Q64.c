#include "main.h"
extern SPI_HandleTypeDef hspi1;
void W25Q64_Start(){
    HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_RESET);
}
void W25Q64_Stop(){
    HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_SET);
}

void W25Q64_Init(){
    __HAL_SPI_ENABLE(&hspi1);
    W25Q64_Stop();
}


void W25Q64_WriteByte(uint8_t Data){
    HAL_SPI_Transmit(&hspi1, &Data, 1, HAL_MAX_DELAY);
}
void W25Q64_ReadByte(uint8_t* Data){
    HAL_SPI_Receive(&hspi1, Data, 1, HAL_MAX_DELAY);
}
void W25Q64_WriteEnable(){
    W25Q64_Start();
    W25Q64_WriteByte(W25Q64_WRITE_ENABLE);
    W25Q64_Stop();
}
void W25Q64_WriteDisable(){
    W25Q64_Start();
    W25Q64_WriteByte(W25Q64_WRITE_DISABLE);
    W25Q64_Stop();
}

void W25Q64_WaitBuzy(){
    uint8_t Status;
    do{
        W25Q64_Start();
        W25Q64_WriteByte(W25Q64_READ_STATUS_REGISTER_1);
        W25Q64_ReadByte(&Status);
        W25Q64_Stop();
    }while((Status&0x01)==0x01);
}

void W25Q64_WriteData(uint32_t Address,uint8_t* Data,uint16_t Size){
    W25Q64_WriteEnable();
    W25Q64_Start();
    W25Q64_WriteByte(W25Q64_PAGE_PROGRAM);
    W25Q64_WriteByte((Address&0xFF0000)>>16);
    W25Q64_WriteByte((Address&0x00FF00)>>8);
    W25Q64_WriteByte(Address&0x0000FF);
    for(int i=0;i<Size;i++){
        W25Q64_WriteByte(Data[i]);
    }
    W25Q64_Stop();
}
void W25Q64_ReadData(uint32_t Address,uint8_t* Data,uint16_t Size){
    W25Q64_Start();
    W25Q64_WriteByte(W25Q64_READ_DATA);
    W25Q64_WriteByte((Address&0xFF0000)>>16);
    W25Q64_WriteByte((Address&0x00FF00)>>8);
    W25Q64_WriteByte(Address&0x0000FF);
    for(int i=0;i<Size;i++){
        W25Q64_ReadByte(&Data[i]);
    }
    W25Q64_Stop();
}
void W25Q64_EraseSector(uint32_t Address){
    W25Q64_WriteEnable();
    W25Q64_Start();
    W25Q64_WriteByte(W25Q64_SECTOR_ERASE_4KB);
    W25Q64_WriteByte((Address&0xFF0000)>>16);
    W25Q64_WriteByte((Address&0x00FF00)>>8);
    W25Q64_WriteByte(Address&0x0000FF);
    W25Q64_Stop();
}

void W25Q64_ReadID(uint8_t* ManufacturerID,uint16_t* DeviceID){
    W25Q64_Start();
    W25Q64_WriteByte(W25Q64_JEDEC_ID);

    W25Q64_ReadByte(ManufacturerID);
    W25Q64_ReadByte((uint8_t*)DeviceID);
    W25Q64_ReadByte(((uint8_t*)DeviceID)+1);
    W25Q64_Stop();
}