use clap::{Parser, Subcommand};
use anyhow::Result;

#[derive(Parser)]
#[command(name = "envguard")]
#[command(about = "Prevents hardcoded secrets and syncs .env files securely", long_about = None)]
struct Cli {
    #[command(subcommand)]
    command: Commands,
}

#[derive(Subcommand)]
enum Commands {
    Scan {
        #[arg(short, long)]
        file: Option<String>,
    },
    Init,
    Push,
    Pull {
        #[arg(short, long)]
        key: String,
    },
}

fn main() -> Result<()> {
    let cli = Cli::parse();

    match &cli.command {
        Commands::Scan { file } => {
            // TODO: Implement Shannon entropy calculation and AST parsing
            println!("Starting envguard secret scanner...");
            if let Some(f) = file {
                println!("Scanning target file: {}", f);
            } else {
                println!("Scanning current directory...");
            }
            println!("Status: [WIP] Entropy scanning module under development.");
        }
        Commands::Init => {
            // TODO: Generate local public/private keys via libsodium
            println!("Initializing envguard workspace...");
            println!("Generating local keypairs...");
            println!("Status: [WIP] Key generation module under development.");
        }
        Commands::Push => {
            // TODO: Encrypt with XSalsa20-Poly1305 and push to backend
            println!("Encrypting local .env file...");
            println!("Status: [WIP] E2EE push payload under development.");
        }
        Commands::Pull { key } => {
            // TODO: Fetch ciphertext and decrypt locally
            println!("Fetching encrypted payload...");
            println!("Using provided Team Key to attempt local decryption...");
            println!("Status: [WIP] E2EE pull decryption under development.");
        }
    }

    Ok(())
}