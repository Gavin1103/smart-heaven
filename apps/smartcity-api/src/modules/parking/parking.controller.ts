import { Body, Controller, Get, Post } from '@nestjs/common'
import { ParkingService } from './parking.service'
import { UpdateParkingDto } from './dto/update-parking.dto'

@Controller('parking')
export class ParkingController {
  constructor(private readonly parkingService: ParkingService) {}

  @Post('update')
  updateParking(@Body() dto: UpdateParkingDto) {
    return this.parkingService.updateParking(dto)
  }

  @Get()
  getAllParking() {
    return this.parkingService.getAllParking()
  }
}