#include <iostream>
using namespace std;

char board[3][3] = {
    {' ',' ',' '},
    {' ',' ',' '},
    {' ',' ',' '},
};

bool isMovesLeft()
{
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            if(board[i][j]==' ')
                return true;
    return false;
}

int evaluate()
{
    // Rows
    for(int i=0;i<3;i++)
    {
        if(board[i][0]==board[i][1] && board[i][1]==board[i][2])
        {
            if(board[i][0]=='X') return 1;
            if(board[i][0]=='O') return -1;
        }
    }

    // Columns
    for(int i=0;i<3;i++)
    {
        if(board[0][i]==board[1][i] && board[1][i]==board[2][i])
        {
            if(board[0][i]=='X') return 1;
            if(board[0][i]=='O') return -1;
        }
    }

    // Diagonals
    if(board[0][0]==board[1][1] && board[1][1]==board[2][2])
    {
        if(board[0][0]=='X') return 1;
        if(board[0][0]=='O') return -1;
    }

    if(board[0][2]==board[1][1] && board[1][1]==board[2][0])
    {
        if(board[0][2]=='X') return 1;
        if(board[0][2]=='O') return -1;
    }

    return 0;
}

int minimax(bool isMax,int depth)
{
    int score = evaluate();

    if(score==1 || score==-1)
        return score;

    if(!isMovesLeft())
        return 0;

    if(depth==0)
        return 0;

    if(isMax)
    {
        int best=-1000;

        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                if(board[i][j]==' ')
                {
                    board[i][j]='X';

                    best=max(best,minimax(false,depth-1));

                    board[i][j]=' ';
                }
            }
        }

        return best;
    }
    else
    {
        int best=1000;

        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                if(board[i][j]==' ')
                {
                    board[i][j]='O';

                    best=min(best,minimax(true,depth-1));

                    board[i][j]=' ';
                }
            }
        }

        return best;
    }
}

pair<int,int> findBestMove()
{
    int bestVal=-1000;
    pair<int,int> bestMove={-1,-1};

    int depthLimit=4;   // AI searches only 4 steps ahead

    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(board[i][j]==' ')
            {
                board[i][j]='X';

                int moveVal=minimax(false,depthLimit);

                board[i][j]=' ';

                if(moveVal>bestVal)
                {
                    bestMove={i,j};
                    bestVal=moveVal;
                }
            }
        }
    }

    return bestMove;
}

void printBoard()
{
    cout<<"\n";

    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            cout<<board[i][j];
            if(j<2) cout<<" | ";
        }

        cout<<"\n";

        if(i<2) cout<<"---------\n";
    }

    cout<<"\n";
}

int main()
{
    int r,c;

    while(true)
    {
        printBoard();

        cout<<"Enter your move (row col): ";
        cin>>r>>c;

        board[r][c]='O';

        if(evaluate()==-1)
        {
            printBoard();
            cout<<"Human Wins\n";
            break;
        }

        if(!isMovesLeft())
        {
            printBoard();
            cout<<"Draw\n";
            break;
        }

        pair<int,int> move=findBestMove();

        board[move.first][move.second]='X';

        if(evaluate()==1)
        {
            printBoard();
            cout<<"AI Wins\n";
            break;
        }

        if(!isMovesLeft())
        {
            printBoard();
            cout<<"Draw\n";
            break;
        }
    }

    return 0;
}