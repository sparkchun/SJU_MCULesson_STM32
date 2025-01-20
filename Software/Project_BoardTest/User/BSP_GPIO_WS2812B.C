/*******************************************************************************
  * @file  HDL_WS2812B.c
  * @author  sparkstudio
  * @version  V1.0
  * @date  09/05/2024
  ******************************************************************************/ 
#include "BSP_GPIO_WS2812B.h"
#include "systick.h"
#include "math.h"

<<<<<<< Updated upstream
#define NUM_LEDS 1
#define MAX_BRIGHTNESS 255
#define BRIGHTNESS 0.2 // è°ƒæ•´äº®åº¦ç³»æ•°ï¼ŒèŒƒå›´0.0åˆ°1.0

uint8_t LED_Data[NUM_LEDS][3]; // Array to store RGB values for each LED

void ws2812b_setColor(uint8_t r, uint8_t g, uint8_t b, uint16_t n)
{
    LED_Data[n][0] = g* ; // WS2812B uses GRB format
    LED_Data[n][1] = r*BRIGHTNESS;
    LED_Data[n][2] = b*BRIGHTNESS;
=======
#define MAX_BRIGHTNESS 255
#define BRIGHTNESS 0.2 // µ÷ÕûÁÁ¶ÈÏµÊı£¬·¶Î§0.0µ½1.0
#define MATRIX_OFFSET 1  // µÚÒ»¸öLEDµÄÆ«ÒÆÁ¿
#define NUM_LEDS       257    // 1¸öµ¥¶ÀµÄLED + 8*32ÕóÁĞ
#define MATRIX_OFFSET  1      // µÚÒ»¸öLEDµÄÆ«ÒÆÁ¿
#define MATRIX_ROWS    8      // ¾ØÕóĞĞÊı
#define MATRIX_COLS    32     // ¾ØÕóÁĞÊı
#define CHARS_PER_LINE 4      // Ã¿ĞĞÏÔÊ¾µÄ×Ö·ûÊı

// ¶¨ÒåÒ»Ğ©»ù´¡ÑÕÉ«
typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} RGB_Color;

uint8_t LED_Data[NUM_LEDS][3]; // Array to store RGB values for each LED

const uint8_t FONT_DATA[36][8] = {
    // 0-9 digits
  

{0x00,0x00,0x7C,0x82,0x82,0x7C,0x00,0x00},/*"0",0*/

{0x00,0x00,0x84,0xFE,0x80,0x00,0x00,0x00},/*"1",1*/

{0x00,0x00,0xC4,0xA2,0x92,0x8C,0x00,0x00},/*"2",2*/

{0x00,0x00,0x44,0x92,0x92,0x6C,0x00,0x00},/*"3",3*/

{0x00,0x00,0x70,0x4C,0xFE,0x40,0x00,0x00},/*"4",4*/

{0x00,0x00,0x9E,0x92,0x92,0x62,0x00,0x00},/*"5",5*/

{0x00,0x00,0x7C,0x92,0x92,0x64,0x00,0x00},/*"6",6*/

{0x00,0x00,0x06,0xE2,0x12,0x0E,0x00,0x00},/*"7",7*/

{0x00,0x00,0x6C,0x92,0x92,0x6C,0x00,0x00},/*"8",8*/

{0x00,0x00,0x4C,0x92,0x92,0x7C,0x00,0x00},/*"9",9*/

{0x00,0x00,0xFC,0x22,0x22,0xFC,0x00,0x00},/*"A",10*/

{0x00,0x00,0xFE,0x92,0x92,0x6C,0x00,0x00},/*"B",11*/

{0x00,0x00,0x7C,0x82,0x82,0x44,0x00,0x00},/*"C",12*/

{0x00,0x00,0xFE,0x82,0x82,0x7C,0x00,0x00},/*"D",13*/

{0x00,0x00,0xFE,0x92,0x92,0x82,0x00,0x00},/*"E",14*/

{0x00,0x00,0xFE,0x12,0x12,0x02,0x00,0x00},/*"F",15*/

{0x00,0x00,0x7C,0x82,0x92,0x74,0x00,0x00},/*"G",16*/

{0x00,0x00,0xFE,0x10,0x10,0xFE,0x00,0x00},/*"H",17*/

{0x00,0x00,0x82,0xFE,0x82,0x00,0x00,0x00},/*"I",18*/

{0x00,0x00,0x60,0x80,0x80,0x7E,0x00,0x00},/*"J",19*/

{0x00,0x00,0xFE,0x10,0x28,0xC6,0x00,0x00},/*"K",20*/

{0x00,0x00,0xFE,0x80,0x80,0x80,0x00,0x00},/*"L",21*/

{0x00,0x00,0xFE,0x0C,0x0C,0xFE,0x00,0x00},/*"M",22*/

{0x00,0x00,0xFE,0x0C,0x30,0xFE,0x00,0x00},/*"N",23*/

{0x00,0x00,0xFE,0x82,0x82,0xFE,0x00,0x00},/*"O",24*/

{0x00,0x00,0xFE,0x12,0x12,0x0C,0x00,0x00},/*"P",25*/

{0x00,0x00,0x7C,0x82,0x92,0x74,0x00,0x00},/*"G",26*/

{0x00,0x00,0xFE,0x32,0x52,0x8C,0x00,0x00},/*"R",27*/

{0x00,0x00,0x4C,0x92,0x92,0x64,0x00,0x00},/*"S",28*/

{0x00,0x00,0x02,0xFE,0x02,0x02,0x00,0x00},/*"T",29*/

{0x00,0x00,0x7E,0x80,0x80,0x7E,0x00,0x00},/*"U",30*/

{0x00,0x00,0x1E,0xE0,0xE0,0x1E,0x00,0x00},/*"V",31*/

{0x00,0x00,0xFE,0x60,0x60,0xFE,0x00,0x00},/*"W",32*/

{0x00,0x00,0xC6,0x38,0x38,0xC6,0x00,0x00},/*"X",33*/

{0x00,0x06,0x08,0xF0,0x08,0x06,0x00,0x00},/*"Y",34*/

{0x00,0x00,0xC2,0xB2,0x9A,0x86,0x00,0x00},/*"Z",35*/


};
const uint8_t FONT_DATA6_8[36][8] = {
{0x00,0x7C,0x82,0x82,0x7C,0x00},/*"0",0*/

{0x00,0x84,0xFE,0x80,0x00,0x00},/*"1",1*/

{0x00,0xC4,0xA2,0x92,0x8C,0x00},/*"2",2*/

{0x00,0x44,0x92,0x92,0x6C,0x00},/*"3",3*/

{0x00,0x70,0x4C,0xFE,0x40,0x00},/*"4",4*/

{0x00,0x9E,0x92,0x92,0x62,0x00},/*"5",5*/

{0x00,0x7C,0x92,0x92,0x64,0x00},/*"6",6*/

{0x00,0x06,0xE2,0x12,0x0E,0x00},/*"7",7*/

{0x00,0x6C,0x92,0x92,0x6C,0x00},/*"8",8*/

{0x00,0x4C,0x92,0x92,0x7C,0x00},/*"9",9*/

{0x00,0xFC,0x22,0x22,0xFC,0x00},/*"A",10*/

{0x00,0xFE,0x92,0x92,0x6C,0x00},/*"B",11*/

{0x00,0x7C,0x82,0x82,0x44,0x00},/*"C",12*/

{0x00,0xFE,0x82,0x82,0x7C,0x00},/*"D",13*/

{0x00,0xFE,0x92,0x92,0x82,0x00},/*"E",14*/

{0x00,0xFE,0x12,0x12,0x02,0x00},/*"F",15*/

{0x00,0x7C,0x82,0x92,0x74,0x00},/*"G",16*/

{0x00,0xFE,0x10,0x10,0xFE,0x00},/*"H",17*/

{0x00,0x82,0xFE,0x82,0x00,0x00},/*"I",18*/

{0x00,0x60,0x80,0x80,0x7E,0x00},/*"J",19*/

{0x00,0xFE,0x10,0x28,0xC6,0x00},/*"K",20*/

{0x00,0xFE,0x80,0x80,0x80,0x00},/*"L",21*/

{0x00,0xFE,0x0C,0x0C,0xFE,0x00},/*"M",22*/

{0x00,0xFE,0x0C,0x30,0xFE,0x00},/*"N",23*/

{0x00,0xFE,0x82,0x82,0xFE,0x00},/*"O",24*/

{0x00,0xFE,0x12,0x12,0x0C,0x00},/*"P",25*/

{0x00,0x7C,0x82,0x92,0x74,0x00},/*"G",26*/

{0x00,0xFE,0x32,0x52,0x8C,0x00},/*"R",27*/

{0x00,0x4C,0x92,0x92,0x64,0x00},/*"S",28*/

{0x00,0x02,0xFE,0x02,0x02,0x00},/*"T",29*/

{0x00,0x7E,0x80,0x80,0x7E,0x00},/*"U",30*/

{0x00,0x1E,0xE0,0xE0,0x1E,0x00},/*"V",31*/

{0x00,0xFE,0x60,0x60,0xFE,0x00},/*"W",32*/

{0x00,0xC6,0x38,0x38,0xC6,0x00},/*"X",33*/

{0x06,0x08,0xF0,0x08,0x06,0x00},/*"Y",34*/

{0x00,0xC2,0xB2,0x9A,0x86,0x00},/*"Z",35*/
};
// Ëæ»úÉú³ÉÒ»¸öÑÕÉ«
RGB_Color getRandomColor(void) {
    RGB_Color color;
    uint8_t colorType = rand() % 7;  // 0-6ÖÖÑÕÉ«ÀàĞÍ
    
    switch(colorType) {
        case 0:  // ºì
            color.r = MAX_BRIGHTNESS; color.g = 0; color.b = 0;
            break;
        case 1:  // ÂÌ
            color.r = 0; color.g = MAX_BRIGHTNESS; color.b = 0;
            break;
        case 2:  // À¶
            color.r = 0; color.g = 0; color.b = MAX_BRIGHTNESS;
            break;
        case 3:  // »Æ
            color.r = MAX_BRIGHTNESS; color.g = MAX_BRIGHTNESS; color.b = 0;
            break;
        case 4:  // ×Ï
            color.r = MAX_BRIGHTNESS; color.g = 0; color.b = MAX_BRIGHTNESS;
            break;
        case 5:  // Çà
            color.r = 0; color.g = MAX_BRIGHTNESS; color.b = MAX_BRIGHTNESS;
            break;
        default: // °×
            color.r = MAX_BRIGHTNESS; color.g = MAX_BRIGHTNESS; color.b = MAX_BRIGHTNESS;
    }
    return color;
>>>>>>> Stashed changes
}

uint8_t LED_Base_Color[5][5] =   
{  
    {MAX_COLOUR,0,0,0,0},/* çº¢ */  
    {0,MAX_COLOUR,0,0,0},/* ç»¿ */  
    {0,0,MAX_COLOUR,0,0},/* è“ */  
    {0,0,0,MAX_COLOUR,0},/* ç™½1 */  
    {0,0,0,0,MAX_COLOUR} /* ç™½2ï¼Œä½†æ­¤ä¾‹ä¸­æœªä½¿ç”¨ */  
};


<<<<<<< Updated upstream
=======
void ws2812b_setColor(uint8_t r, uint8_t g, uint8_t b, uint16_t n)
{
    LED_Data[n][0] = g*BRIGHTNESS; // WS2812B uses GRB format
    LED_Data[n][1] = r*BRIGHTNESS;
    LED_Data[n][2] = b*BRIGHTNESS;
}



>>>>>>> Stashed changes
/**
  * @brief  åˆå§‹åŒ–IOæ§åˆ¶å£
  * @param  
  * @retval None
  */
void ws2811_init(void)
{
  GPIO_InitTypeDef  GPIO_InitStructure;
 	
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	//ä½¿èƒ½PAç«¯å£æ—¶é’Ÿ
	
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;  //WS2811-->PA.0 ç«¯å£é…ç½®
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;  //æ¨æŒ½è¾“å‡º
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; //IOå£é€Ÿåº¦ä¸º50MHz
  GPIO_Init(GPIOA, &GPIO_InitStructure);	 //æ ¹æ®è®¾å®šå‚æ•°åˆå§‹åŒ–GPIOA.0
  GPIO_ResetBits(GPIOA,GPIO_Pin_7);	 //PA.0 è¾“å‡ºä½ç”µå¹³	
}


/**
  * @brief  ws281xæ¨¡å—ç”¨åˆ°çš„å»¶æ—¶å‡½æ•°
  * @param  delay_num :å»¶æ—¶æ•° ï¼ˆ72Mç³»ç»Ÿæ—¶é’Ÿï¼Œç¤ºæ³¢å™¨æµ‹é‡å»¶æ—¶æ—¶é—´ =420ns+ (delay_num-1) * 130ns ï¼‰
  * @retval None
  */
void ws281x_delay(unsigned int delay_num)
{
  while(delay_num--);   
}
/**
<<<<<<< Updated upstream
  * @brief  æ ¹æ®WS281xèŠ¯ç‰‡æ—¶åºå›¾ç¼–å†™çš„å‘é€0ç ï¼Œ1ç î–˜RESETç çš„å‡½æ•°
=======
  * @brief  ¸ù¾İWS281xĞ¾Æ¬Ê±ĞòÍ¼±àĞ´µÄ·¢ËÍ0Âë£¬1Âë?RRESETÂëµÄº¯Êı
>>>>>>> Stashed changes
  * @param  
  * @retval None
  */
void ws281x_sendLow(void)   //å‘é€0ç 
{
   WS2812B_HIGH; WS2812B_HIGH;WS2812B_HIGH;//çº¦0.250ns
   WS2812B_LOW; //çº¦0.250ns
   ws281x_delay(2); //420+260=680
}

void ws281x_sendHigh(void)   //å‘é€1ç 
{
  WS2812B_HIGH;
  ws281x_delay(2);
  WS2812B_LOW;WS2812B_LOW;WS2812B_LOW;
//  ws281x_delay(1);
}

void ws2811_Reset(void)        //å‘é€RESETç 
{ 
  WS2812B_LOW; 
  ws281x_delay(1200);  
  
}



/**
  * @brief  å‘é€ç‚¹äº®ä¸€ä¸ªç¯çš„æ•°æ®ï¼ˆå³24bitï¼‰
  * @param  datï¼šé¢œè‰²çš„24ä½ç¼–ç 
  * @retval None
  */
void ws281x_sendOne(uint32_t dat)   
{
  int8_t i;
  unsigned char byte;
  for(i = 0; i <24; i++)
  {
    byte = dat & (0x800000>>i);  //ä½æ“ä½œï¼Œè¯»å–datæ•°æ®çš„ä»é«˜ä½å¼€å§‹æ•°ï¼Œç¬¬iä½,é«˜ä½åœ¨å‰
    if(byte == 0)
    {
      ws281x_sendLow();
    }
    else
    {
      ws281x_sendHigh();
    }
  }
}

void ws2811_OFF_ONE(void)        //ç­ç¯
{  
  ws281x_sendOne(0);
}

/**
  * @brief  å‘é€ç‚¹äº®ä¸€ä¸ªç¯çš„æ•°æ®ï¼ˆå³24bitï¼‰
  * @param  datï¼šé¢œè‰²çš„24ä½ç¼–ç 
  * @retval None
  */
void ws281x_sendOneRGB(uint8_t r,uint8_t g,uint8_t b)   
{
  int8_t i,j;
	uint8_t rgb[3];
  unsigned char byte;
	rgb[0]=r;rgb[1]=g;rgb[2]=b;
	for(j = 0; j <3; j++)
	{		
		for(i= 0; i <8; i++)
		{
			byte = rgb[j] &(0x80>>i);  //ä½æ“ä½œï¼Œè¯»å–datæ•°æ®çš„ç¬¬iä½			
			if(byte == 0)
			{
				ws281x_sendLow();				
			}
			else
			{
				ws281x_sendHigh();
			}
		}
	}
}

void ws2812b_show(void)
{
	uint16_t i;
  for (i = 0; i < NUM_LEDS; i++)
  {
      ws281x_sendOneRGB(LED_Data[i][0], LED_Data[i][1], LED_Data[i][2]);
  }
}
<<<<<<< Updated upstream

/**
 * @brief ç”ŸæˆWS2812B LEDçš„å½©è™¹å¾ªç¯æ•ˆæœã€‚
 * 
 * è¯¥å‡½æ•°åœ¨WS2812B LEDä¸Šå¾ªç¯æ˜¾ç¤ºå½©è™¹çš„æ‰€æœ‰é¢œè‰²ã€‚
 * å®ƒé€šè¿‡é¢œè‰²è½®çš„5ä¸ªå¾ªç¯è¿­ä»£ï¼Œæ›´æ–°æ¡å¸¦ä¸­æ¯ä¸ªLEDçš„é¢œè‰²ã€‚
 * æ¯ä¸ªLEDçš„é¢œè‰²ç”±å…¶åœ¨é¢œè‰²è½®ä¸Šçš„ä½ç½®å†³å®šï¼Œè¯¥ä½ç½®åŸºäºå½“å‰è¿­ä»£å’ŒLEDçš„æ€»æ•°è®¡ç®—ã€‚
 * 
 * @param wait æ¯æ¬¡é¢œè‰²æ›´æ–°ä¹‹é—´çš„å»¶è¿Ÿæ—¶é—´ï¼ˆæ¯«ç§’ï¼‰ã€‚
 */
void rainbowCycle(uint8_t wait)
{
    uint16_t i, j;

    for (j = 0; j < 256 * 5; j++) // 5 cycles of all colors on the wheel
    {
        for (i = 0; i < NUM_LEDS; i++)
        {
            uint16_t wheelPos = (i * 256 / NUM_LEDS + j) & 255;
            if (wheelPos < 85)
            {
                ws2812b_setColor(wheelPos * 3, 255 - wheelPos * 3, 0, i);
            }
            else if (wheelPos < 170)
            {
                wheelPos -= 85;
                ws2812b_setColor(255 - wheelPos * 3, 0, wheelPos * 3, i);
            }
            else
            {
                wheelPos -= 170;
                ws2812b_setColor(0, wheelPos * 3, 255 - wheelPos * 3, i);
            }
        }
        ws2812b_show();
        Delay_ms_SysTick(200);
    }
}
=======
>>>>>>> Stashed changes

/**
 * @brief Éú³ÉWS2812B LEDµÄ²ÊºçÑ­»·Ğ§¹û¡£
 * 
 * ¸Ãº¯ÊıÔÚWS2812B LEDÉÏÑ­»·ÏÔÊ¾²ÊºçµÄËùÓĞÑÕÉ«¡£
 * ËüÍ¨¹ıÑÕÉ«ÂÖµÄ5¸öÑ­»·µü´ú£¬¸üĞÂÌõ´øÖĞÃ¿¸öLEDµÄÑÕÉ«¡£
 * Ã¿¸öLEDµÄÑÕÉ«ÓÉÆäÔÚÑÕÉ«ÂÖÉÏµÄÎ»ÖÃ¾ö¶¨£¬¸ÃÎ»ÖÃ»ùÓÚµ±Ç°µü´úºÍLEDµÄ×ÜÊı¼ÆËã¡£
 * 
 * @param wait Ã¿´ÎÑÕÉ«¸üĞÂÖ®¼äµÄÑÓ³ÙÊ±¼ä£¨ºÁÃë£©¡£
 */
void rainbowCycle(uint8_t wait)
{
    uint16_t i, j;

    for (j = 0; j < 256 * 5; j++) // 5 cycles of all colors on the wheel
    {
        for (i = 0; i < NUM_LEDS; i++)
        {
            uint16_t wheelPos = (i * 256 / NUM_LEDS + j) & 255;
            if (wheelPos < 85)
            {
                ws2812b_setColor(wheelPos * 3, 255 - wheelPos * 3, 0, i);
            }
            else if (wheelPos < 170)
            {
                wheelPos -= 85;
                ws2812b_setColor(255 - wheelPos * 3, 0, wheelPos * 3, i);
            }
            else
            {
                wheelPos -= 170;
                ws2812b_setColor(0, wheelPos * 3, 255 - wheelPos * 3, i);
            }
        }
        ws2812b_show();
        Delay_ms_SysTick(10);
    }
}

int displayCharacter(char character) {
    uint8_t index;
    uint8_t isValid;
    uint8_t i;
    uint8_t row;
    uint8_t col;
    uint8_t pixel;
    uint8_t ledIndex;
    
    isValid = 0;
    
    // Input validation
    if (character >= '0' && character <= '9') {
        index = character - '0';
        isValid = 1;
    }
    else if (character >= 'A' && character <= 'Z') {
        index = (character - 'A') + 10;
        isValid = 1;
    }
    else if (character >= 'a' && character <= 'z') {
        index = (character - 'a') + 10;
        isValid = 1;
    }
    
    // Display error pattern if invalid input
    if (!isValid) {
        // µÚÒ»¸öLEDÉèÎª¹Ø±Õ×´Ì¬
        ws2812b_setColor(0, 0, 0, 0);
        
        // ÏÔÊ¾´íÎóÍ¼°¸ÔÚ¾ØÕóÉÏ
        for (i = 0; i < 64; i++) {
            ws2812b_setColor(MAX_BRIGHTNESS, 0, 0, i + MATRIX_OFFSET);
        }
        ws2812b_show();
        return -1;
    }
    
    // µÚÒ»¸öLEDÉèÎª¹Ø±Õ×´Ì¬
    ws2812b_setColor(0, 0, 0, 0);
    
    // Display character with snake-like arrangement
    for (row = 0; row < 8; row++) {
        for (col = 0; col < 8; col++) {
            // ĞŞ¸Ä£º´ÓÓÒÏò×ó¶ÁÈ¡Î»£¬ÒÔ½â¾ö¾µÏñÎÊÌâ
            pixel = (FONT_DATA[index][row] >> col) & 0x01;
            
            // ¼ÆËãÉßĞÎÅÅÁĞµÄLEDË÷Òı
            if (row % 2 == 0) {
                // Å¼ÊıĞĞ£¬´Ó×óµ½ÓÒ
                ledIndex = row * 8 + col + MATRIX_OFFSET;
            } else {
                // ÆæÊıĞĞ£¬´ÓÓÒµ½×ó
                ledIndex = row * 8 + (7 - col) + MATRIX_OFFSET;
            }
            
            if (pixel) {
                ws2812b_setColor(0, MAX_BRIGHTNESS, 0, ledIndex); // Green for character
            } else {
                ws2812b_setColor(0, 0, 0, ledIndex); // Off
            }
        }
    }
    ws2812b_show();
    return 0;
}
/**
 * @brief ²âÊÔWS2812BµÄ´®Áª·½Ê½
 * @param delay_ms: Ã¿¸öLEDµãÁÁµÄÑÓÊ±Ê±¼ä(ms)
 */
void testWS2812B_Connection(uint16_t delay_ms) {
    uint16_t i;
    
    // ÏÈÇå³ıËùÓĞLED
    for(i = 0; i < NUM_LEDS; i++) {
        ws2812b_setColor(0, 0, 0, i);
    }
    ws2812b_show();
    
    // µÚÒ»¸ö¶ÀÁ¢µÄLED²âÊÔ
    ws2812b_setColor(MAX_BRIGHTNESS, 0, 0, 0); // ºìÉ«
    ws2812b_show();
    Delay_ms_SysTick(delay_ms * 2);  // ÑÓÊ±ÉÔ³¤Ò»Ğ©
    ws2812b_setColor(0, 0, 0, 0);
    ws2812b_show();
    
    // ²âÊÔ8*32¾ØÕó
    for(i = MATRIX_OFFSET; i < NUM_LEDS; i++) {
        // µ±Ç°LEDÏÔÊ¾ÂÌÉ«
        ws2812b_setColor(0, MAX_BRIGHTNESS, 0, i);
        
        // Ç°Ò»¸öLEDÏÔÊ¾½Ï°µµÄºìÉ«£¨±ãÓÚ¹Û²ì×ßÏò£©
        if(i > MATRIX_OFFSET) {
            ws2812b_setColor(MAX_BRIGHTNESS/8, 0, 0, i-1);
        }
        
        ws2812b_show();
        Delay_ms_SysTick(delay_ms);
        
        // Çå³ıÇ°Ò»¸öLED
        if(i > MATRIX_OFFSET) {
            ws2812b_setColor(0, 0, 0, i-1);
        }
    }
    
    // ×îºóÇå³ıËùÓĞLED
    for(i = 0; i < NUM_LEDS; i++) {
        ws2812b_setColor(0, 0, 0, i);
    }
    ws2812b_show();
}
/**
 * @brief ÔÚ8*32 LED¾ØÕóÉÏÏÔÊ¾×î¶à4¸ö×Ö·û
 * @param str: ÒªÏÔÊ¾µÄ×Ö·û´®
 * @return 0 if successful, -1 if invalid input
 */
int displayString(const char* str) {
    uint16_t i;
    uint8_t row;
    uint8_t col;
    uint8_t charPos;
    uint8_t index;
    uint16_t ledIndex;
    uint8_t data;
    uint8_t strLen = strlen(str);
    
    // ²ÎÊı¼ì²é
    if(strLen == 0) {
        return -1;
    }
    
    // ¼ì²é×Ö·û´®³¤¶ÈÊÇ·ñ³¬³öÏÔÊ¾·¶Î§
    if(strLen > 4) {  // ¼ÙÉèÏÔÊ¾ÇøÓò×î¶àÈİÄÉ4¸ö×Ö·û
        return -2;
    }
    
    // Çå³ıËùÓĞLED
    for(i = 0; i < NUM_LEDS; i++) {
        ws2812b_setColor(0, 0, 0, i);
    }
    
    // ÏÔÊ¾×Ö·û´®
    for(charPos = 0; charPos < strLen; charPos++) {
        // »ñÈ¡×Ö·ûË÷Òı
        if(str[charPos] >= '0' && str[charPos] <= '9') {
            index = str[charPos] - '0';
        } else if(str[charPos] >= 'A' && str[charPos] <= 'Z') {
            index = (str[charPos] - 'A') + 10;
        } else if(str[charPos] >= 'a' && str[charPos] <= 'z') {
            index = (str[charPos] - 'a') + 10;
        } else {
            continue;  // Ìø¹ıÎŞĞ§×Ö·û
        }
        
        // ÏÔÊ¾µ±Ç°×Ö·û
        for(col = 0; col < 8; col++) {
            data = FONT_DATA[index][col];
            for(row = 0; row < 8; row++) {
                // ¼ÆËãÊµ¼ÊµÄLEDË÷Òı£¬¿¼ÂÇÉßĞÎ×ßÏß
                if((charPos * 8 + col) % 2 == 0) {
                    // Å¼ÊıÁĞ£¬±£³ÖÔ­Ñù£¨´ÓÉÏµ½ÏÂ£©
                    ledIndex = MATRIX_OFFSET + (charPos * 8 + col) * 8 + row;
                } else {
                    // ÆæÊıÁĞ£¬ĞèÒª·´×ª£¨´ÓÏÂµ½ÉÏ£©
                    ledIndex = MATRIX_OFFSET + (charPos * 8 + col) * 8 + (7 - row);
                }
                
                // ¼ì²é¶ÔÓ¦Î»ÊÇ·ñÎª1
                if(data & (1 << row)) {
                    ws2812b_setColor(0, MAX_BRIGHTNESS, 0, ledIndex);
                }
            }
        }
    }
    
    // È·±£¶ÀÁ¢LED¹Ø±Õ
    ws2812b_setColor(0, 0, 0, 0);
    ws2812b_show();
    return 0;
}
/**
 * @brief ²âÊÔ×Ö¿âÈ¡Ä£ÊÇ·ñÕıÈ·
 * @param delay_ms: Ã¿¸ö×Ö·ûÏÔÊ¾µÄÊ±¼ä(ms)
 */
void testFontData(uint16_t delay_ms) {
    uint16_t i;
    uint8_t row;
    uint8_t col;
    char testChar;
    uint8_t index;
    uint16_t ledIndex;
    uint8_t data;
    
    // 1. ²âÊÔÊı×Ö 0-9
    for(testChar = '0'; testChar <= '9'; testChar++) {
        // Çå³ıËùÓĞLED
        for(i = 0; i < NUM_LEDS; i++) {
            ws2812b_setColor(0, 0, 0, i);
        }
        
        // »ñÈ¡×ÖÌåÊı¾İË÷Òı
        index = testChar - '0';
        
        // ÏÔÊ¾µ±Ç°×Ö·û
        for(col = 0; col < 8; col++) {
            data = FONT_DATA[index][col];
            for(row = 0; row < 8; row++) {
                // ¼ÆËãÊµ¼ÊµÄLEDË÷Òı£¬¿¼ÂÇÉßĞÎ×ßÏß
                if(col % 2 == 0) {
                    // Å¼ÊıÁĞ£¬±£³ÖÔ­Ñù£¨´ÓÉÏµ½ÏÂ£©
                    ledIndex = MATRIX_OFFSET + col * 8 + row;
                } else {
                    // ÆæÊıÁĞ£¬ĞèÒª·´×ª£¨´ÓÏÂµ½ÉÏ£©
                    ledIndex = MATRIX_OFFSET + col * 8 + (7 - row);
                }
                
                // ¼ì²é¶ÔÓ¦Î»ÊÇ·ñÎª1
                if(data & (1 << row)) {
                    ws2812b_setColor(0, MAX_BRIGHTNESS, 0, ledIndex); // ÂÌÉ«ÏÔÊ¾Êı×Ö
                }
            }
        }
        
        ws2812b_show();
        Delay_ms_SysTick(delay_ms);
    }
    
    // 2. ²âÊÔ×ÖÄ¸ A-Z
    for(testChar = 'A'; testChar <= 'Z'; testChar++) {
        // Çå³ıËùÓĞLED
        for(i = 0; i < NUM_LEDS; i++) {
            ws2812b_setColor(0, 0, 0, i);
        }
        
        // »ñÈ¡×ÖÌåÊı¾İË÷Òı
        index = (testChar - 'A') + 10;  // ×ÖÄ¸´ÓË÷Òı10¿ªÊ¼
        
        // ÏÔÊ¾µ±Ç°×Ö·û
        for(col = 0; col < 8; col++) {
            data = FONT_DATA[index][col];
            for(row = 0; row < 8; row++) {
                // ¼ÆËãÊµ¼ÊµÄLEDË÷Òı£¬¿¼ÂÇÉßĞÎ×ßÏß
                if(col % 2 == 0) {
                    // Å¼ÊıÁĞ£¬±£³ÖÔ­Ñù£¨´ÓÉÏµ½ÏÂ£©
                    ledIndex = MATRIX_OFFSET + col * 8 + row;
                } else {
                    // ÆæÊıÁĞ£¬ĞèÒª·´×ª£¨´ÓÏÂµ½ÉÏ£©
                    ledIndex = MATRIX_OFFSET + col * 8 + (7 - row);
                }
                
                // ¼ì²é¶ÔÓ¦Î»ÊÇ·ñÎª1
                if(data & (1 << row)) {
                    ws2812b_setColor(MAX_BRIGHTNESS, 0, 0, ledIndex); // ºìÉ«ÏÔÊ¾×ÖÄ¸
                }
            }
        }
        
        ws2812b_show();
        Delay_ms_SysTick(delay_ms);
    }
    
    // 3. ×îºóÇå³ıÏÔÊ¾
    for(i = 0; i < NUM_LEDS; i++) {
        ws2812b_setColor(0, 0, 0, i);
    }
    ws2812b_show();
}
/**
 * @brief ÏÔÊ¾µ¥¸ö×Ö·ûÓÃÓÚµ÷ÊÔ
 * @param ch: ÒªÏÔÊ¾µÄ×Ö·û
 * @param color: ÏÔÊ¾ÑÕÉ« (0:ºì, 1:ÂÌ, 2:À¶)
 */
void debugCharacter(char ch, uint8_t color) {
    uint16_t index, i, row, col;
    uint8_t r, g, b;
    uint16_t ledIndex;

    // ÉèÖÃÑÕÉ«
    switch(color) {
        case 0: r = MAX_BRIGHTNESS; g = 0; b = 0; break;  // ºì
        case 1: r = 0; g = MAX_BRIGHTNESS; b = 0; break;  // ÂÌ
        case 2: r = 0; g = 0; b = MAX_BRIGHTNESS; break;  // À¶
        default: r = g = b = MAX_BRIGHTNESS; break;       // °×
    }
    
    // Çå³ıÏÔÊ¾
    for(i = 0; i < NUM_LEDS; i++) {
        ws2812b_setColor(0, 0, 0, i);
    }
    
    // »ñÈ¡×ÖÌåË÷Òı
    if(ch >= '0' && ch <= '9') {
        index = ch - '0';
    } else if(ch >= 'A' && ch <= 'Z') {
        index = (ch - 'A') + 10;
    } else if(ch >= 'a' && ch <= 'z') {
        index = (ch - 'a') + 10;
    } else {
        return;  // ÎŞĞ§×Ö·û
    }
    
    // ÏÔÊ¾×Ö·û²¢´òÓ¡µ÷ÊÔĞÅÏ¢
   // printf("\nDebug character '%c' (index: %d)\n", ch, index);
    for(row = 0; row < 8; row++) {
        for(col = 0; col < 8; col++) {           
            if(col % 2 == 0) {
                ledIndex = MATRIX_OFFSET + col * 8 + row;
           //     printf("%c", (FONT_DATA[index][col] & (1 << row)) ? '*' : '.');
            } else {
                ledIndex = MATRIX_OFFSET + col * 8 + (7 - row);
           //     printf("%c", (FONT_DATA[index][col] & (1 << (7-row))) ? '*' : '.');
            }
            
            if(FONT_DATA[index][col] & (1 << row)) {
                ws2812b_setColor(r, g, b, ledIndex);
            }
        }
        //printf("\n");
    }
    
    ws2812b_show();
}
/**
  * @brief  å‘¼å¸ç¯æ•ˆæœæ¼”ç¤º
  * @param   
  * @retval None
**/
void RGB_Breath(void)  
{  
    int16_t i, j, k;  
    uint8_t Rdata, Gdata, Bdata;  
    double rate;  
    for (j = 0; j < 1; j++) // å¾ªç¯å››ç§é¢œè‰²  
    {  
        // å¸æ°”è¿‡ç¨‹  
        for (k = 0; k < 100; k++)  
        {  
            rate =  ((double)k / (double)255);  
            Rdata = LED_Base_Color[j][0] * rate;  
            Gdata = LED_Base_Color[j][1] * rate;  
            Bdata = LED_Base_Color[j][2] * rate;  
            for(i = 0; i < 1; i++)  
            {  
                ws281x_sendOneRGB(Rdata, Gdata, Bdata);  
            }  
            ws281x_delay(60000); ws281x_delay(60000); ws281x_delay(60000); ws281x_delay(60000);  //ä¸€ä¸ª60000çº¦7.8ms
        } 
         // å‘¼æ°”è¿‡ç¨‹ 				
				 for (k = 100; k >0; k--)  
        {  
            rate =  ((double)k / (double)255);  
            Rdata = LED_Base_Color[j][0] * rate;  
            Gdata = LED_Base_Color[j][1] * rate;  
            Bdata = LED_Base_Color[j][2] * rate;  
            for(i = 0; i < 1; i++)  
            {  
                ws281x_sendOneRGB(Rdata, Gdata, Bdata);  
            }  
            ws281x_delay(60000); ws281x_delay(60000); ws281x_delay(60000); ws281x_delay(60000);  
        }
    }  
}

/**
 * @brief ÏÔÊ¾¹ö¶¯×Ö·û´®
 * @param str: ÒªÏÔÊ¾µÄ×Ö·û´®
 * @param scrollDelay: Ã¿´ÎÒÆ¶¯µÄÑÓÊ±(ms)
 * @return 0 if successful, -1 if invalid input
 */
int displayScrollString(const char* str, uint16_t scrollDelay) {
    uint16_t i;
    uint8_t row;
    uint8_t col;
    uint8_t charPos;
    uint8_t index;
    uint16_t ledIndex;
    uint8_t data;
    int16_t offset;
    uint8_t strLen;
    int16_t charStartCol;
    int16_t actualCol;
    RGB_Color color;
    strLen = strlen(str);
    
    // ²ÎÊı¼ì²é
    if( strLen == 0) {
        return -1;
    }
    
    // Èç¹û×Ö·û´®³¤¶ÈĞ¡ÓÚµÈÓÚ4£¬Ö±½ÓÏÔÊ¾
    if(strLen <= 4) {
        return displayString(str);
    }
    
    // ´Ó×îÓÒ±ß¿ªÊ¼¹ö¶¯
    for(offset = -32; offset < ((strLen-5) * 6); offset++) {
        // Çå³ıËùÓĞLED
        for(i = 0; i < NUM_LEDS; i++) {
            ws2812b_setColor(0, 0, 0, i);
        }
        
        // ÏÔÊ¾¿É¼ûÇøÓòµÄ×Ö·û
        for(charPos = 0; charPos < strLen; charPos++) {
            charStartCol = charPos * 6 - offset;  // ×Ö·ûµÄÆğÊ¼ÁĞÎ»ÖÃ
            
            // Èç¹û×Ö·ûÍêÈ«ÔÚ¿É¼ûÇøÓòÍâ£¬Ìø¹ı
            if(charStartCol < -7 || charStartCol >= 32) continue;
            
            // »ñÈ¡×Ö·ûË÷Òı
            if(str[charPos] >= '0' && str[charPos] <= '9') {
                index = str[charPos] - '0';
            } else if(str[charPos] >= 'A' && str[charPos] <= 'Z') {
                index = (str[charPos] - 'A') + 10;
            } else if(str[charPos] >= 'a' && str[charPos] <= 'z') {
                index = (str[charPos] - 'a') + 10;
            } else {
                continue;  // Ìø¹ıÎŞĞ§×Ö·û
            }
            
            // ÏÔÊ¾µ±Ç°×Ö·ûµÄ¿É¼û²¿·Ö
            for(col = 0; col < 6; col++) {
                actualCol = charStartCol + col;
                
                // Ö»ÏÔÊ¾ÔÚ¿É¼ûÇøÓòÄÚµÄÁĞ
                if(actualCol < 0 || actualCol >= 32) continue;
                
                data = FONT_DATA6_8[index][col];
                for(row = 0; row < 8; row++) {
                    // ¼ÆËãÊµ¼ÊµÄLEDË÷Òı£¬¿¼ÂÇÉßĞÎ×ßÏß
                    if(actualCol % 2 == 0) {
                        // Å¼ÊıÁĞ£¬´ÓÉÏµ½ÏÂ
                        ledIndex = MATRIX_OFFSET + actualCol * 8 + row;
                    } else {
                        // ÆæÊıÁĞ£¬´ÓÏÂµ½ÉÏ
                        ledIndex = MATRIX_OFFSET + actualCol * 8 + (7 - row);
                    }
                    
                    // ¼ì²é¶ÔÓ¦Î»ÊÇ·ñÎª1
                    if(data & (1 << row)) {
                       // ws2812b_setColor(0, MAX_BRIGHTNESS, 0, ledIndex);
                       // ÎªÃ¿¸öLEDÉú³ÉËæ»úÑÕÉ«
                        color = getRandomColor();
                        ws2812b_setColor(color.r, color.g, color.b, ledIndex);
                    }
                }
            }
        }
        
        // È·±£¶ÀÁ¢LED¹Ø±Õ
        ws2812b_setColor(0, 0, 0, 0);
        ws2812b_show();
        Delay_ms_SysTick(scrollDelay);
    }
    
    return 0;
}

 
