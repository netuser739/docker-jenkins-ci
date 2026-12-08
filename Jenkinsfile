
pipeline {
    agent any

    environment {
        IMAGE = 'netuser739/cpp-jenkins-app'
    }

    stages {
        stage('Lint') {
            steps {
                sh '''
                    docker build -f Dockerfile.ci --target lint .
                '''
            }
        }

        stage('Unit Tests') {
            steps {
                sh '''
                    docker build --no-cache -f Dockerfile.ci --target unit-tests .
                '''
            }
        }

        stage('Build') {
            steps {
                sh 'docker build -t $IMAGE:$BUILD_NUMBER .'
            }
        }

        stage('Test') {
            steps {
                sh '''
                    docker run --rm $IMAGE:$BUILD_NUMBER > output.txt
                    cat output.txt
                    grep -q "Hello from Docker and Jenkins! CI/CD updated!" output.txt
                '''
            }
        }

        stage('Push') {
            steps {
                withCredentials([usernamePassword(
                    credentialsId: 'dockerhub-credentials',
                    usernameVariable: 'DOCKER_USER',
                    passwordVariable: 'DOCKER_TOKEN'
                )]) {
                    sh '''
                        set +x
                        export DOCKER_CONFIG="$(mktemp -d)"
                        trap 'docker logout >/dev/null 2>&1 || true; rm -rf "$DOCKER_CONFIG"' EXIT
                        printf '%s' "$DOCKER_TOKEN" | docker login -u "$DOCKER_USER" --password-stdin
                        docker tag $IMAGE:$BUILD_NUMBER $IMAGE:latest
                        docker push $IMAGE:$BUILD_NUMBER
                        docker push $IMAGE:latest
                    '''
                }
            }
        }

        stage('Deploy') {
            steps {
                sh '''
                    docker rm -f cpp-jenkins-deployed 2>/dev/null || true

                    docker run --name cpp-jenkins-deployed \
                        $IMAGE:$BUILD_NUMBER

                    docker ps -a --filter name=cpp-jenkins-deployed
                '''
            }
        }
    }

    post {
        success {
            echo 'All CI/CD stages completed successfully!'
        }
        failure {
            echo 'Pipeline failed!'
        }
    }
}
