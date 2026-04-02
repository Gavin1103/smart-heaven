export interface ApiResponse<T> {
    timestamp: string;
    status: number;
    success: true;
    message: string;
    data: T;
}
