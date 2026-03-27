export interface ApiErrorResponse {
    timestamp: string;
    status: number;
    success: false;
    message: string;
    errors?: string[];
}