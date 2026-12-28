#ifndef LIS3DSH_H_
#define LIS3DSH_H_

#include <stdbool.h>
#include <stdint.h>

/* acceleration in g, 1 g = 9.81 m/s2 */
typedef struct
{
	float x;
	float y;
	float z;
}accel_t;

/* sets up the sensor, false if it does not answer correctly */
bool lis3dsh_init(void);

/* reads all three axes, false if the transfer failed */
bool lis3dsh_read(accel_t *accel);

/* last value of the ID register, 0x3F is a LIS3DSH */
uint8_t lis3dsh_last_id(void);

#endif /* LIS3DSH_H_ */
