use axum::{routing::get, Router};
use tokio::net::TcpListener;

async fn test_handler() -> &'static str {
    "API works 🚀"
}

#[tokio::main]
async fn main() {
    let app = Router::new().route("/test", get(test_handler));

    let listener = TcpListener::bind("127.0.0.1:3000")
        .await
        .expect("Failed to bind to address");

    println!("Server running on http://127.0.0.1:3000");

    axum::serve(listener, app)
        .await
        .expect("Server error");
}
